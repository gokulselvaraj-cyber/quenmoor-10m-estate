// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-voyage - for the monthly bordereau

import { validateApacLiabilityVoyage } from './apac-liability-voyage.validator';

describe('validateApacLiabilityVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateApacLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacLiabilityVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability voyage enriches after the broker amends the slip. */
export function isApacLiabilityVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage screens when the vessel changes flag. */
export function isApacLiabilityVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage re-rates when the vessel changes flag. */
export function isApacLiabilityVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability voyage extracts for sanction screening. */
export function isApacLiabilityVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage posts ahead of the audit cut-off. */
export function isApacLiabilityVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability voyage flags before it reaches the ledger. */
export function isApacLiabilityVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage loads ahead of the audit cut-off. */
export function isApacLiabilityVoyageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

