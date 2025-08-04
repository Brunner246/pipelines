import math
from dataclasses import dataclass

@dataclass
class Point3D:
    x: int = 0
    y: int = 0
    z: int = 0

    def distance(self):
        return math.sqrt(self.x ** 2 + self.y ** 2 + self.z ** 2)

    def __str__(self):
        return f"Point3D({self.x}, {self.y}, {self.z})"

class Node:
    counter = 0

    def __init__(self, x, y, z):
        self.position = Point3D(x, y, z)
        Node.counter += 1
        print(f"Node created: {self.position}, total count: {Node.counter}")

    def get_position(self):
        return self.position

    def __str__(self):
        return str(self.position)

class PipelineTest:
    def __init__(self):
        self.positions = [
            Point3D(1, 2, 3),
            Point3D(4, 5, 6),
            Point3D(7, 8, 9)
        ]
        self.transform_lambda_call_counter = 0
        self.filter_lambda_call_counter = 0

    def transform(self, point):
        x, y, z = point.x << 1, point.y, point.z
        self.transform_lambda_call_counter += 1
        print(f"transform call counter {self.transform_lambda_call_counter}")
        return Node(x, y, z)

    def filter(self, node):
        self.filter_lambda_call_counter += 1
        print(f"filter call counter {self.filter_lambda_call_counter}")
        return node.get_position().distance() < 50

    def continous_pipeline_processing(self):
        view = filter(self.filter, map(self.transform, self.positions))
        for node in view:
            print(f"{node}\n")

        print("\n=============== CONTINOUS ===============")
        print(f"transformLambdaCallCounter is {self.transform_lambda_call_counter} times called")
        print(f"filterLambdaCallCounter is {self.filter_lambda_call_counter} times called")
        print("=================================\n")

    def step_by_step_pipeline_processing(self):
        print("\n\n=============== STEP BY STEP ===============\n")
        self.transform_lambda_call_counter = 0
        self.filter_lambda_call_counter = 0

        transformed_nodes = map(self.transform, self.positions)
        filtered_nodes = list(filter(self.filter, transformed_nodes))

        for node in filtered_nodes:
            print(f"{node}\n")

        print("\n=================================")
        print(f"transformLambdaCallCounter is {self.transform_lambda_call_counter} times called")
        print(f"filterLambdaCallCounter is {self.filter_lambda_call_counter} times called")
        print("=================================")

if __name__ == "__main__":
    test = PipelineTest()
    test.continous_pipeline_processing()
    test.step_by_step_pipeline_processing()