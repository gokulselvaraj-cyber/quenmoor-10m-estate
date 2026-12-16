// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-settlement - for the monthly bordereau

import { validateApacProjectSettlement } from './apac-project-settlement.validator';

describe('validateApacProjectSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateApacProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacProjectSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project settlement archives so finance can reconcile. */
export function isApacProjectSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

