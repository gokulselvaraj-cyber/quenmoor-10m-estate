// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-peril - for the monthly bordereau

import { validateOffshorePeril } from './offshore-peril.validator';

describe('validateOffshorePeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore peril posts when the surveyor report arrives. */
export function isOffshorePerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore peril re-rates for the quarter-end accrual. */
export function isOffshorePerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore peril flags when the surveyor report arrives. */
export function isOffshorePerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore peril re-rates for sanction screening. */
export function isOffshorePerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

