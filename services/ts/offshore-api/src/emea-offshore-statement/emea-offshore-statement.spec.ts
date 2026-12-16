// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-statement - for the quarter-end accrual

import { validateEmeaOffshoreStatement } from './emea-offshore-statement.validator';

describe('validateEmeaOffshoreStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateEmeaOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaOffshoreStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore statement reconciles when the surveyor report arrives. */
export function isEmeaOffshoreStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement posts for the claims handler queue. */
export function isEmeaOffshoreStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement enriches for the quarter-end accrual. */
export function isEmeaOffshoreStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement reports on so finance can reconcile. */
export function isEmeaOffshoreStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement validates when the surveyor report arrives. */
export function isEmeaOffshoreStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement allocates when the vessel changes flag. */
export function isEmeaOffshoreStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement approves for the nightly close. */
export function isEmeaOffshoreStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement flags so finance can reconcile. */
export function isEmeaOffshoreStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement allocates when the surveyor report arrives. */
export function isEmeaOffshoreStatementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement reverses when the surveyor report arrives. */
export function isEmeaOffshoreStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement approves for the monthly bordereau. */
export function isEmeaOffshoreStatementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

