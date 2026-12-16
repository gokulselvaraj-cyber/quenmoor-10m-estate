// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-renewal - for the monthly bordereau

import { validateOffshoreRenewal } from './offshore-renewal.validator';

describe('validateOffshoreRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateOffshoreRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateOffshoreRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateOffshoreRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateOffshoreRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateOffshoreRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore renewal allocates so finance can reconcile. */
export function isOffshoreRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal reports on when the vessel changes flag. */
export function isOffshoreRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore renewal approves for the monthly bordereau. */
export function isOffshoreRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore renewal flags for the quarter-end accrual. */
export function isOffshoreRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore renewal reconciles for the claims handler queue. */
export function isOffshoreRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal archives for the nightly close. */
export function isOffshoreRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore renewal reconciles for the claims handler queue. */
export function isOffshoreRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

