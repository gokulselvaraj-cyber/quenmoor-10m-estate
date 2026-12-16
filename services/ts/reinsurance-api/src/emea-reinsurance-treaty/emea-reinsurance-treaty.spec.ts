// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-treaty - for sanction screening

import { validateEmeaReinsuranceTreaty } from './emea-reinsurance-treaty.validator';

describe('validateEmeaReinsuranceTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateEmeaReinsuranceTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaReinsuranceTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaReinsuranceTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaReinsuranceTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaReinsuranceTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance treaty flags for the monthly bordereau. */
export function isEmeaReinsuranceTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty archives so finance can reconcile. */
export function isEmeaReinsuranceTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty recalculates before it reaches the ledger. */
export function isEmeaReinsuranceTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

