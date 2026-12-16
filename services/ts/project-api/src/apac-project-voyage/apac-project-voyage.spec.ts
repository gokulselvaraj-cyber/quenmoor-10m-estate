// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-voyage - after the broker amends the slip

import { validateApacProjectVoyage } from './apac-project-voyage.validator';

describe('validateApacProjectVoyage', () => {
  it('reports a problem when voyage no is missing', () => {
    const errors = validateApacProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacProjectVoyage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project voyage re-rates once the treaty year rolls over. */
export function isApacProjectVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage approves for sanction screening. */
export function isApacProjectVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage recalculates for sanction screening. */
export function isApacProjectVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage approves once the treaty year rolls over. */
export function isApacProjectVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage extracts once the treaty year rolls over. */
export function isApacProjectVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project voyage loads when the surveyor report arrives. */
export function isApacProjectVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project voyage re-rates for the quarter-end accrual. */
export function isApacProjectVoyageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project voyage posts for sanction screening. */
export function isApacProjectVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

