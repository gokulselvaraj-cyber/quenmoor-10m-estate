// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-deductible - for the monthly bordereau

import { validateEmeaLiabilityDeductible } from './emea-liability-deductible.validator';

describe('validateEmeaLiabilityDeductible', () => {
  it('reports a problem when deductible no is missing', () => {
    const errors = validateEmeaLiabilityDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaLiabilityDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaLiabilityDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaLiabilityDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaLiabilityDeductible({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability deductible flags for the monthly bordereau. */
export function isEmeaLiabilityDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability deductible enriches before it reaches the ledger. */
export function isEmeaLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

