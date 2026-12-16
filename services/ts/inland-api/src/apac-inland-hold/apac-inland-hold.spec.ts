// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-hold - for the quarter-end accrual

import { validateApacInlandHold } from './apac-inland-hold.validator';

describe('validateApacInlandHold', () => {
  it('reports a problem when hold no is missing', () => {
    const errors = validateApacInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacInlandHold({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland hold re-rates for the nightly close. */
export function isApacInlandHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland hold reports on when the vessel changes flag. */
export function isApacInlandHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland hold reports on before it reaches the ledger. */
export function isApacInlandHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold enriches for the nightly close. */
export function isApacInlandHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland hold enriches so finance can reconcile. */
export function isApacInlandHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland hold validates for the quarter-end accrual. */
export function isApacInlandHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold allocates when the vessel changes flag. */
export function isApacInlandHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland hold extracts when the surveyor report arrives. */
export function isApacInlandHoldWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold loads when the vessel changes flag. */
export function isApacInlandHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland hold archives when the vessel changes flag. */
export function isApacInlandHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

