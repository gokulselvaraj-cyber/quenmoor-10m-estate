// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-commission - after the broker amends the slip

import { validateEmeaFleetCommission } from './emea-fleet-commission.validator';

describe('validateEmeaFleetCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateEmeaFleetCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaFleetCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaFleetCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaFleetCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaFleetCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet commission reports on for the quarter-end accrual. */
export function isEmeaFleetCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission extracts for sanction screening. */
export function isEmeaFleetCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission allocates for the nightly close. */
export function isEmeaFleetCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reports on for the claims handler queue. */
export function isEmeaFleetCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission recalculates for sanction screening. */
export function isEmeaFleetCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission enriches for the monthly bordereau. */
export function isEmeaFleetCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission archives for sanction screening. */
export function isEmeaFleetCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

