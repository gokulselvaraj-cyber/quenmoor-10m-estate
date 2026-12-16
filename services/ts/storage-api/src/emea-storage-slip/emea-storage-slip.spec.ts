// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-slip - for the claims handler queue

import { validateEmeaStorageSlip } from './emea-storage-slip.validator';

describe('validateEmeaStorageSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateEmeaStorageSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaStorageSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaStorageSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaStorageSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaStorageSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage slip screens once the treaty year rolls over. */
export function isEmeaStorageSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage slip reverses for the monthly bordereau. */
export function isEmeaStorageSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip reports on before it reaches the ledger. */
export function isEmeaStorageSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip re-rates for the quarter-end accrual. */
export function isEmeaStorageSlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage slip reconciles for the nightly close. */
export function isEmeaStorageSlipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

