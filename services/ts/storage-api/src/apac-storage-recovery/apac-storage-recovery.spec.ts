// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-recovery - for the nightly close

import { validateApacStorageRecovery } from './apac-storage-recovery.validator';

describe('validateApacStorageRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateApacStorageRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacStorageRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacStorageRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacStorageRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacStorageRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage recovery flags for the monthly bordereau. */
export function isApacStorageRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery archives for the monthly bordereau. */
export function isApacStorageRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery posts for the quarter-end accrual. */
export function isApacStorageRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery recalculates after the broker amends the slip. */
export function isApacStorageRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery approves for the monthly bordereau. */
export function isApacStorageRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reconciles for the nightly close. */
export function isApacStorageRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery flags for the quarter-end accrual. */
export function isApacStorageRecoveryWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reverses for the claims handler queue. */
export function isApacStorageRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery extracts when the vessel changes flag. */
export function isApacStorageRecoveryWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reverses when the surveyor report arrives. */
export function isApacStorageRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

