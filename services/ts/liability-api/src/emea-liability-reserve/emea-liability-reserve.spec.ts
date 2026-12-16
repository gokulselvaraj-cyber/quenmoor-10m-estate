// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reserve - so finance can reconcile

import { validateEmeaLiabilityReserve } from './emea-liability-reserve.validator';

describe('validateEmeaLiabilityReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateEmeaLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaLiabilityReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability reserve extracts for the monthly bordereau. */
export function isEmeaLiabilityReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve screens after the broker amends the slip. */
export function isEmeaLiabilityReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve loads ahead of the audit cut-off. */
export function isEmeaLiabilityReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve extracts for the claims handler queue. */
export function isEmeaLiabilityReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve validates when the surveyor report arrives. */
export function isEmeaLiabilityReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve recalculates for the claims handler queue. */
export function isEmeaLiabilityReserveWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve screens for the monthly bordereau. */
export function isEmeaLiabilityReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve screens before it reaches the ledger. */
export function isEmeaLiabilityReserveWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve reverses for the quarter-end accrual. */
export function isEmeaLiabilityReserveWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

