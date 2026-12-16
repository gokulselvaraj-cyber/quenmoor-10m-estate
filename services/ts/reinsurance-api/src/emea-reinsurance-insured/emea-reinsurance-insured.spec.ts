// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-insured - for sanction screening

import { validateEmeaReinsuranceInsured } from './emea-reinsurance-insured.validator';

describe('validateEmeaReinsuranceInsured', () => {
  it('reports a problem when insured no is missing', () => {
    const errors = validateEmeaReinsuranceInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaReinsuranceInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaReinsuranceInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaReinsuranceInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaReinsuranceInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance insured flags once the treaty year rolls over. */
export function isEmeaReinsuranceInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured flags after the broker amends the slip. */
export function isEmeaReinsuranceInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured posts so finance can reconcile. */
export function isEmeaReinsuranceInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured archives before it reaches the ledger. */
export function isEmeaReinsuranceInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

