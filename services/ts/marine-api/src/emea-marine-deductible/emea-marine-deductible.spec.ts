// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-deductible - for the monthly bordereau

import { validateEmeaMarineDeductible } from './emea-marine-deductible.validator';

describe('validateEmeaMarineDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateEmeaMarineDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaMarineDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaMarineDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaMarineDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaMarineDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine deductible enriches after the broker amends the slip. */
export function isEmeaMarineDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible flags for sanction screening. */
export function isEmeaMarineDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible re-rates once the treaty year rolls over. */
export function isEmeaMarineDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible validates after the broker amends the slip. */
export function isEmeaMarineDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible archives for the monthly bordereau. */
export function isEmeaMarineDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

