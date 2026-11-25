#include "gtest/gtest.h"
#include "PathChecker.h"

using namespace ThorsAnvil::Nisse::MCP;


TEST(PathCheckerTest, Construct)
{
    PathChecker         pm("");
}

TEST(PathCheckerTest, SimplePathExactMatch)
{
    PathChecker         pm{"http://path1/path2/path3"};
    EXPECT_FALSE(pm.isTemplate());
}

TEST(PathCheckerTest, NameMatch)
{
    PathChecker         pm{"http://path1/{name}/path3"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_TRUE(pm.match("http://path1/path2/path3", values));

    ASSERT_EQ(1, std::size(values));
    EXPECT_EQ("name", values.begin()->first);
    EXPECT_EQ("path2", values.begin()->second);
}

TEST(PathCheckerTest, NameMatchSuffix)
{
    PathChecker         pm{"http://path1/{name}SUFFIX/path3"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_TRUE(pm.match("http://path1/path2SUFFIX/path3", values));

    ASSERT_EQ(1, std::size(values));
    EXPECT_EQ("name", values.begin()->first);
    EXPECT_EQ("path2", values.begin()->second);
}

TEST(PathCheckerTest, NameMatchPrefix)
{
    PathChecker         pm{"http://path1/PREFIX{name}/path3"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_TRUE(pm.match("http://path1/PREFIXpath2/path3", values));

    ASSERT_EQ(1, std::size(values));
    EXPECT_EQ("name", values.begin()->first);
    EXPECT_EQ("path2", values.begin()->second);
}

TEST(PathCheckerTest, NameMatchFail)
{
    PathChecker         pm{"http://path1/{name}/path3"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_FALSE(pm.match("http://path1A/path2/path3", values));

    EXPECT_EQ(0, std::size(values));
}

TEST(PathCheckerTest, NameMatchSuffixFail)
{
    PathChecker         pm{"http://path1/{name}SUFFIX1/path3"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_FALSE(pm.match("http://path1/path2SUFFIX/path3", values));

    EXPECT_EQ(0, std::size(values));
}

TEST(PathCheckerTest, NameMatchPrefixFail)
{
    PathChecker         pm{"http://path1/PREFIX{name}/path3"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_FALSE(pm.match("http://path1/1PREFIXpath2/path3", values));

    EXPECT_EQ(0, std::size(values));
}

TEST(PathCheckerTest, NameMatchMultiple)
{
    PathChecker         pm{"http://path1/{name}/{id}"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_TRUE(pm.match("http://path1/path2/path3", values));

    ASSERT_EQ(2, std::size(values));
    EXPECT_EQ("name", (++values.begin())->first);
    EXPECT_EQ("path2", (++values.begin())->second);
    EXPECT_EQ("id", values.begin()->first);
    EXPECT_EQ("path3", values.begin()->second);
}

TEST(PathCheckerTest, NameMatchEverything)
{
    PathChecker         pm{"{all}"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_TRUE(pm.match("http://path1/path2/path3", values));

    ASSERT_EQ(1, std::size(values));
    EXPECT_EQ("all", values.begin()->first);
    EXPECT_EQ("http://path1/path2/path3", values.begin()->second);
}

TEST(PathCheckerTest, NameMatchFront)
{
    PathChecker         pm{"{prefix}/path3"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_TRUE(pm.match("http://path1/path2/path3", values));

    ASSERT_EQ(1, std::size(values));
    EXPECT_EQ("prefix", values.begin()->first);
    EXPECT_EQ("http://path1/path2", values.begin()->second);
}

TEST(PathCheckerTest, NameMatchBack)
{
    PathChecker         pm{"http://path1{suffix}"};
    EXPECT_TRUE(pm.isTemplate());


    TemplateValueMap    values;
    EXPECT_TRUE(pm.match("http://path1/path2/path3", values));

    ASSERT_EQ(1, std::size(values));
    EXPECT_EQ("suffix", values.begin()->first);
    EXPECT_EQ("/path2/path3", values.begin()->second);
}

TEST(PathCheckerTest, InvalidTemplate)
{
    EXPECT_THROW(
            PathChecker  pm{"http://path/{blob"},
            std::runtime_error
    );
}

TEST(PathCheckerTest, FailToMatchURI)
{
    PathChecker         pm{"http://path1"};
    TemplateValueMap    values;
    EXPECT_FALSE(pm.match("http://path10", values));
}

TEST(PathCheckerTest, FailPartialMatch)
{
    PathChecker         pm{"http://path1/{Bob}/path2/{Tail}"};
    TemplateValueMap    values;
    EXPECT_FALSE(pm.match("http://path1/XX/path3/tail", values));
}

