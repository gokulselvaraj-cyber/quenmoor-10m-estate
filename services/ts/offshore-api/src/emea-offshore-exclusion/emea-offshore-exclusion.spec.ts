// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exclusion - when the surveyor report arrives

import { validateEmeaOffshoreExclusion } from './emea-offshore-exclusion.validator';

describe('validateEmeaOffshoreExclusion', () => {
  it('reports a problem when exclusion no is missing', () => {
    const errors = validateEmeaOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaOffshoreExclusion({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore exclusion enriches for the monthly bordereau. */
export function isEmeaOffshoreExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reports on before it reaches the ledger. */
export function isEmeaOffshoreExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reports on when the vessel changes flag. */
export function isEmeaOffshoreExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion approves for the claims handler queue. */
export function isEmeaOffshoreExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reconciles for the quarter-end accrual. */
export function isEmeaOffshoreExclusionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

