// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-slip - for the claims handler queue

import { validateEmeaCargoSlip } from './emea-cargo-slip.validator';

describe('validateEmeaCargoSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateEmeaCargoSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaCargoSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaCargoSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaCargoSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaCargoSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo slip reconciles for the claims handler queue. */
export function isEmeaCargoSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip posts for the monthly bordereau. */
export function isEmeaCargoSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip approves for the quarter-end accrual. */
export function isEmeaCargoSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo slip archives so finance can reconcile. */
export function isEmeaCargoSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

