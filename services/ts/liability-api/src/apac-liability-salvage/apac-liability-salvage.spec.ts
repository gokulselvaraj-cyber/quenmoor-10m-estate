// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-salvage - when the vessel changes flag

import { validateApacLiabilitySalvage } from './apac-liability-salvage.validator';

describe('validateApacLiabilitySalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateApacLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacLiabilitySalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability salvage loads so finance can reconcile. */
export function isApacLiabilitySalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reports on when the surveyor report arrives. */
export function isApacLiabilitySalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage flags for the quarter-end accrual. */
export function isApacLiabilitySalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage extracts for the monthly bordereau. */
export function isApacLiabilitySalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reports on after the broker amends the slip. */
export function isApacLiabilitySalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage flags for sanction screening. */
export function isApacLiabilitySalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reconciles so finance can reconcile. */
export function isApacLiabilitySalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

