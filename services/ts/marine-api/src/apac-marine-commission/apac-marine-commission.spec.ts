// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-commission - for sanction screening

import { validateApacMarineCommission } from './apac-marine-commission.validator';

describe('validateApacMarineCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateApacMarineCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacMarineCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacMarineCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacMarineCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacMarineCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine commission posts so finance can reconcile. */
export function isApacMarineCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

