// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-condition - for the nightly close

import { validateStorageCondition } from './storage-condition.validator';

describe('validateStorageCondition', () => {
  it('reports a problem when condition no is missing', () => {
    const errors = validateStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateStorageCondition({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage condition recalculates before it reaches the ledger. */
export function isStorageConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition enriches for the quarter-end accrual. */
export function isStorageConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition extracts after the broker amends the slip. */
export function isStorageConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition reconciles when the surveyor report arrives. */
export function isStorageConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition flags for the claims handler queue. */
export function isStorageConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition enriches before it reaches the ledger. */
export function isStorageConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition flags once the treaty year rolls over. */
export function isStorageConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition screens before it reaches the ledger. */
export function isStorageConditionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition flags when the vessel changes flag. */
export function isStorageConditionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition reconciles for sanction screening. */
export function isStorageConditionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

