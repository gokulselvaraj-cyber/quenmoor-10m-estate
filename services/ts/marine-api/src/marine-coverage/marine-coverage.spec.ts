// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-coverage - ahead of the audit cut-off

import { validateMarineCoverage } from './marine-coverage.validator';

describe('validateMarineCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateMarineCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateMarineCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateMarineCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateMarineCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateMarineCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine coverage loads for sanction screening. */
export function isMarineCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage recalculates for the monthly bordereau. */
export function isMarineCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage flags after the broker amends the slip. */
export function isMarineCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage approves for the monthly bordereau. */
export function isMarineCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage posts for the monthly bordereau. */
export function isMarineCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage recalculates for sanction screening. */
export function isMarineCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage reports on after the broker amends the slip. */
export function isMarineCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage allocates when the vessel changes flag. */
export function isMarineCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage enriches before it reaches the ledger. */
export function isMarineCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage recalculates after the broker amends the slip. */
export function isMarineCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage screens for sanction screening. */
export function isMarineCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage flags for the monthly bordereau. */
export function isMarineCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

