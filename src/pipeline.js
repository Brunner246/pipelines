class Point3D {
    constructor(x = 0, y = 0, z = 0) {
        this.x = x;
        this.y = y;
        this.z = z;
    }

    distance() {
        return Math.sqrt(this.x ** 2 + this.y ** 2 + this.z ** 2);
    }

    toString() {
        return `Point3D(${this.x}, ${this.y}, ${this.z})`;
    }
}

class Node {
    static counter = 0;

    constructor(x, y, z) {
        this.position = new Point3D(x, y, z);
        Node.counter++;
        console.log(`Node created: ${this.position}, total count: ${Node.counter}`);
    }

    getPosition() {
        return this.position;
    }

    toString() {
        return this.position.toString();
    }
}

class PipelineTest {
    constructor() {
        this.positions = [
            new Point3D(1, 2, 3),
            new Point3D(4, 5, 6),
            new Point3D(7, 8, 9)
        ];
        this.transformLambdaCallCounter = 0;
        this.filterLambdaCallCounter = 0;
    }

    transform = (point) => {
        let { x, y, z } = point;
        x <<= 1;
        this.transformLambdaCallCounter++;
        console.log(`transform call counter ${this.transformLambdaCallCounter}`);
        return new Node(x, y, z);
    };

    filter = (node) => {
        this.filterLambdaCallCounter++;
        console.log(`filter call counter ${this.filterLambdaCallCounter}`);
        return node.getPosition().distance() < 50;
    };

    continousPipelineProcessing() {
        const view = this.positions
            .map(this.transform)
            .filter(this.filter);

        view.forEach(node => console.log(node + "\n"));

        console.log("\n=================================");
        console.log(`transformLambdaCallCounter is ${this.transformLambdaCallCounter} times called`);
        console.log(`filterLambdaCallCounter is ${this.filterLambdaCallCounter} times called`);
        console.log("=================================");
    }

    stepByStepPipelineProcessing() {
        console.log("\n\n=============== STEP BY STEP ===============");
        this.transformLambdaCallCounter = 0;
        this.filterLambdaCallCounter = 0;

        const transformedNodes = this.positions.map(this.transform);
        const filteredNodes = transformedNodes.filter(this.filter);

        filteredNodes.forEach(node => console.log(node + "\n"));

        console.log("\n=================================");
        console.log(`transformLambdaCallCounter is ${this.transformLambdaCallCounter} times called`);
        console.log(`filterLambdaCallCounter is ${this.filterLambdaCallCounter} times called`);
        console.log("=================================");
    }
}

const test = new PipelineTest();
test.continousPipelineProcessing();
test.stepByStepPipelineProcessing();