#include "Client.h"

using namespace ThorsAnvil::Nisse::MCP;

Client::Client(ClientArgs&& args)
    : application{}
    , transport{application, application, [&](OptSerializableId id, int code){error(id, code);}}
    , reactor{transport}
{
    if (args.appPath != "") {
        // Create the appropriate stream (Connected to an application)
        application = ThorsAnvil::ThorsSocket::SocketStream{ThorsAnvil::ThorsSocket::ExecutableFile{args.appPath, args.appArgs}};
    }
    else {
        throw std::runtime_error("Only support local application");
    }

    requestedVersion = std::move(args.supportedVersions);
    std::sort(std::begin(requestedVersion), std::end(requestedVersion));

    cacheState[Discovery].forceUpdate   = args.autoUpdateExpiredCache;
    cacheState[Prompts].forceUpdate     = args.autoUpdateExpiredCache;
    cacheState[Tools].forceUpdate       = args.autoUpdateExpiredCache;
    cacheState[Resources].forceUpdate   = args.autoUpdateExpiredCache;

    retrieveFromServerDiscovery([&]()
    {
        if (serverInfo.prompts) {
            retrieveFromServer(Prompts);
        }
        if (serverInfo.tools) {
            retrieveFromServer(Tools);
        }
        if (serverInfo.resources) {
            retrieveFromServer(Resources);
        }
    });

    // Start a thread running the reactor.
    reactorThread = std::thread{[&](){reactor.run();}};
}

Client::~Client()
{
    reactorThread.join();
}

void Client::error(OptSerializableId id, int code)
{
    std::cerr << "Error: " << (id.has_value() ? std::get<long>(id.value()) : 0) << " Code => " << code << "\n";
}

Version Client::findMaximumSharedVersion(Versions const& client, Versions const& server)
{
    std::size_t c = 0;
    std::size_t s = 0;

    while (c < client.size() && s < server.size()) {
        if (client[c] == server[s]) {
            return client[c];
        }

        ++((client[c] > server[s]) ? c : s);
    }
    throw std::runtime_error("Server and client don't support a shared protocol");
}

void Client::retrieveFromServer(CachedData data, std::function<void()>&& followup)
{
    switch (data)
    {
        case Discovery: retrieveFromServerDiscovery(std::move(followup));break;
        case Prompts:
            std::cerr << "TODO: Implement retrieve Prompts\n";
            break;
        case Tools:
            std::cerr << "TODO: Implement retrieve Tools\n";
            break;
        case Resources:
            std::cerr << "TODO: Implement retrieve Resources\n";
            break;
    }
}

void Client::retrieveFromServerDiscovery(std::function<void()>&& followup)
{
    transport.sendRequest<Json::DiscoverRequest>(Json::RequestParams{}, [&, followup = std::move(followup)](Json::DiscoverResultDecode const& response)
    {
        if (response.resultType != Json::ResultType::complete) {
            // Error
            // TODO: If the resultType is asking for user Input then we need to get info from the user
            //       and call again providing the inputs required.
            std::cerr << "Throwing: Not Complete\n";
            throw std::runtime_error("Discover not complete not handled");
        }
        if (response.cacheScope != Json::CacheScope::Public) {
            // ????
            // TODO: Handle Private context
            //       This is a future todo.
            std::cerr << "Not Public\n";
        }
        serverInfo.prompts                  = response.capabilities.prompts.has_value();
        serverInfo.tools                    = response.capabilities.tools.has_value();
        serverInfo.resources                = response.capabilities.resources.has_value();

        cacheState[Prompts].serverNotify    = serverInfo.prompts    && response.capabilities.prompts.value().listChanged.value_or(true);
        cacheState[Tools].serverNotify      = serverInfo.tools      && response.capabilities.tools.value().listChanged.value_or(true);
        cacheState[Resources].serverNotify  = serverInfo.resources  && response.capabilities.resources.value().listChanged.value_or(true);


        Versions    serverVersions{response.supportedVersions};
        std::sort(std::begin(serverVersions), std::end(serverVersions));
        currentVersion  = findMaximumSharedVersion(requestedVersion, serverVersions);

        if (response._meta.has_value()) {
            serverInfo.icons        = response._meta.value().serverInfo.icons.value_or({});
            serverInfo.name         = response._meta.value().serverInfo.name;
            serverInfo.version      = response._meta.value().serverInfo.version;
            serverInfo.title        = response._meta.value().serverInfo.title.value_or({});
            serverInfo.description  = response._meta.value().serverInfo.description.value_or({});
            serverInfo.websiteUrl   = response._meta.value().serverInfo.websiteUrl.value_or({});
        }
        serverInfo.instructions = response.instructions.value_or({});
        serverInfo.ttl          = std::chrono::milliseconds{response.ttlMs};

        followup();
    });
}
