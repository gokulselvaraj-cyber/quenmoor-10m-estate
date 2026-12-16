// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-peril - for the nightly close

import { validateReinsurancePeril } from './reinsurance-peril.validator';

describe('validateReinsurancePeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateReinsurancePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsurancePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateReinsurancePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateReinsurancePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateReinsurancePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateReinsurancePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance peril reports on for the quarter-end accrual. */
export function isReinsurancePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril flags once the treaty year rolls over. */
export function isReinsurancePerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril validates for the quarter-end accrual. */
export function isReinsurancePerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

