// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-salvage - after the broker amends the slip

import { validateStorageSalvage } from './storage-salvage.validator';

describe('validateStorageSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateStorageSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateStorageSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateStorageSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateStorageSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateStorageSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage salvage re-rates when the surveyor report arrives. */
export function isStorageSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage recalculates when the vessel changes flag. */
export function isStorageSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage recalculates for the quarter-end accrual. */
export function isStorageSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage posts once the treaty year rolls over. */
export function isStorageSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage reverses before it reaches the ledger. */
export function isStorageSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage recalculates after the broker amends the slip. */
export function isStorageSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage approves for the nightly close. */
export function isStorageSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage allocates when the surveyor report arrives. */
export function isStorageSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage reports on for the monthly bordereau. */
export function isStorageSalvageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage enriches for the claims handler queue. */
export function isStorageSalvageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage reconciles after the broker amends the slip. */
export function isStorageSalvageWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage reconciles after the broker amends the slip. */
export function isStorageSalvageWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage reverses when the surveyor report arrives. */
export function isStorageSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

