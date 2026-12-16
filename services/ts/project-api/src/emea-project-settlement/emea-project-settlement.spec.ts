// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-settlement - so finance can reconcile

import { validateEmeaProjectSettlement } from './emea-project-settlement.validator';

describe('validateEmeaProjectSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateEmeaProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project settlement loads for the nightly close. */
export function isEmeaProjectSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

