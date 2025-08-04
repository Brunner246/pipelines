#include <gtest/gtest.h>
#include <algorithm>
#include <format>
#include <iostream>
#include <ranges>
#include <vector>

class Node;
struct Point3D;
std::ostream &operator <<(std::ostream &os, const Point3D &point);
std::ostream &operator<<(std::ostream &os, const Node &node);

struct Point3D
{
    int x{};
    int y{};
    int z{};

    [[nodiscard]] double distance() const
    {
        return std::sqrt(x * x + y * y + z * z);
    }

    [[nodiscard]] double distanceFrom(const Point3D &other) const
    {
        return std::sqrt((x - other.x) * (x - other.x) +
            (y - other.y) * (y - other.y) +
            (z - other.z) * (z - other.z));
    }
};

class Node
{
    Point3D position{};
    static inline int counter = 0;

public:
    Node(const int x, const int y, const int z)
        : position{.x = x, .y = y, .z = z}
    {
        ++counter;
        std::cout << "Node created: " << position << ", total count: " << counter << "\n";
    }

    [[nodiscard]] Point3D getPosition() const
    {
        return position;
    }
};

std::ostream &operator <<(std::ostream &os, const Point3D &point)
{
    return os << "Point3D(" << point.x << ", " << point.y << ", " << point.z << ")";
}
std::ostream &operator<<(std::ostream &os, const Node &node)
{
    return os << node.getPosition();
}

class PipelineTest: public ::testing::Test
{
protected:
    std::vector<Point3D> positions{
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int transformLambdaCallCounter = 0;
    int filterLambdaCallCounter = 0;

    std::function<Node(Point3D)> transform;
    std::function<bool(Node)> filter;

    void SetUp() override
    {
        transform = [this](const Point3D point)
        {
            auto temp = Point3D(point);
            auto &[x, y, z] = temp;
            x <<= 1;
            ++transformLambdaCallCounter; // Side-effect to count calls
            std::cout << "transform call counter " << transformLambdaCallCounter << "\n";
            return Node(x, y, z);  // Side-effect used to create an Element
        };
        filter = [this](const Node node)
        {
            ++filterLambdaCallCounter; // Side-effect to count calls
            std::cout << "filter call counter " << filterLambdaCallCounter << "\n";
            return node.getPosition().distance() < 50;
        };
    }

    void TearDown() override
    {
        transformLambdaCallCounter = 0;
        filterLambdaCallCounter = 0;
    }
};

TEST_F(PipelineTest, ContinousPipelineProcessing)
{
    std::vector<Point3D> results(positions.size());
    std::vector<int> numbers(4, 100);
    std::ranges::copy(numbers, std::ostream_iterator<int>(std::cout, "\n"));

    auto view = positions
        | std::ranges::views::transform(transform)
        | std::ranges::views::filter(filter);

    std::ranges::copy(view, std::ostream_iterator<Node>(std::cout, "\n\n"));

    std::cout << "\n=================================\n";
    std::cout << "transformLambdaCallCounter is " << transformLambdaCallCounter << " times called\n";
    std::cout << "filterLambdaCallCounter is " << filterLambdaCallCounter << " times called\n";
    std::cout << "=================================\n";

#pragma region Expected Output
    EXPECT_EQ(transformLambdaCallCounter, 6);
    EXPECT_EQ(filterLambdaCallCounter, 3);
#pragma endregion Expected Output
}

TEST_F(PipelineTest, StepByStepPipelineProcessing)
{
    std::cout << "\n\n=============== HOW TO DO ===============\n";
    transformLambdaCallCounter = 0;

    // step 1
    std::vector<Node> transformedNodes;
    std::ranges::transform(positions, std::back_inserter(transformedNodes), transform);

    // step 2
    std::vector<Node> filteredNodes;
    std::ranges::copy(transformedNodes | std::ranges::views::filter(filter),
                      std::back_inserter(filteredNodes));

    std::cout << "\n=================================\n";
    std::cout << "transformLambdaCallCounter is " << transformLambdaCallCounter << " times called\n";
    std::cout << "=================================\n";

#pragma region Expected Output
    EXPECT_EQ(transformLambdaCallCounter, 3);
    EXPECT_EQ(filterLambdaCallCounter, 3);
#pragma endregion Expected Output
}
