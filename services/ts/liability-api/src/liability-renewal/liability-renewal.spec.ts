// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-renewal - so finance can reconcile

import { validateLiabilityRenewal } from './liability-renewal.validator';

describe('validateLiabilityRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateLiabilityRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateLiabilityRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateLiabilityRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateLiabilityRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateLiabilityRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability renewal allocates when the surveyor report arrives. */
export function isLiabilityRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal extracts so finance can reconcile. */
export function isLiabilityRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal extracts once the treaty year rolls over. */
export function isLiabilityRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal reconciles after the broker amends the slip. */
export function isLiabilityRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal re-rates ahead of the audit cut-off. */
export function isLiabilityRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal loads once the treaty year rolls over. */
export function isLiabilityRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

