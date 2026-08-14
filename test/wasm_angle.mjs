import assert from "node:assert/strict";
import fs from "node:fs";

const bytes = fs.readFileSync(process.argv[2]);
const { instance } = await WebAssembly.instantiate(bytes);
const unwind = instance.exports.box3d_unwind_angle;
const pi = Math.fround(3.14159265359);
const values = [
	0,
	-0,
	pi,
	-pi,
	Math.fround(3 * pi),
	Math.fround(-3 * pi),
	Math.fround(5 * pi),
	Math.fround(-5 * pi),
	Math.fround(1e10),
	Math.fround(-1e10),
	instance.exports.box3d_float_max(),
	-instance.exports.box3d_float_max(),
];

for (const value of values) {
	const actual = unwind(value);
	assert.ok(actual >= -pi && actual <= pi, `${value} reduced to ${actual}`);
}

assert.equal(Object.is(unwind(0), 0), true);
assert.equal(Object.is(unwind(-0), -0), true);
assert.equal(Number.isNaN(unwind(Number.NaN)), true);
assert.equal(Number.isNaN(unwind(Number.POSITIVE_INFINITY)), true);
assert.equal(Number.isNaN(unwind(Number.NEGATIVE_INFINITY)), true);
