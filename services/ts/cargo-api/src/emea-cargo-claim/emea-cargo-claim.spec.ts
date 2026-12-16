// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-claim - for the claims handler queue

import { validateEmeaCargoClaim } from './emea-cargo-claim.validator';

describe('validateEmeaCargoClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateEmeaCargoClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaCargoClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaCargoClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaCargoClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaCargoClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo claim screens so finance can reconcile. */
export function isEmeaCargoClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reverses before it reaches the ledger. */
export function isEmeaCargoClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim recalculates ahead of the audit cut-off. */
export function isEmeaCargoClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim posts ahead of the audit cut-off. */
export function isEmeaCargoClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim extracts for the monthly bordereau. */
export function isEmeaCargoClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim recalculates for the nightly close. */
export function isEmeaCargoClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim posts for sanction screening. */
export function isEmeaCargoClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim posts when the surveyor report arrives. */
export function isEmeaCargoClaimWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim validates for the monthly bordereau. */
export function isEmeaCargoClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim enriches for the nightly close. */
export function isEmeaCargoClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim screens so finance can reconcile. */
export function isEmeaCargoClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim screens when the surveyor report arrives. */
export function isEmeaCargoClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

