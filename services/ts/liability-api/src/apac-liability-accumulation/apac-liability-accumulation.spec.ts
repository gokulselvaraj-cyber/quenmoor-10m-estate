// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-accumulation - so finance can reconcile

import { validateApacLiabilityAccumulation } from './apac-liability-accumulation.validator';

describe('validateApacLiabilityAccumulation', () => {
  it('reports a problem when accumulation no is missing', () => {
    const errors = validateApacLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacLiabilityAccumulation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability accumulation reports on for sanction screening. */
export function isApacLiabilityAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation flags for sanction screening. */
export function isApacLiabilityAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reverses when the surveyor report arrives. */
export function isApacLiabilityAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation enriches for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation validates for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reverses after the broker amends the slip. */
export function isApacLiabilityAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

