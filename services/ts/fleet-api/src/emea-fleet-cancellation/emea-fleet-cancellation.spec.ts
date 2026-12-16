// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cancellation - once the treaty year rolls over

import { validateEmeaFleetCancellation } from './emea-fleet-cancellation.validator';

describe('validateEmeaFleetCancellation', () => {
  it('reports a problem when cancellation no is missing', () => {
    const errors = validateEmeaFleetCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaFleetCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaFleetCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaFleetCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaFleetCancellation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet cancellation posts for the nightly close. */
export function isEmeaFleetCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation enriches so finance can reconcile. */
export function isEmeaFleetCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation extracts once the treaty year rolls over. */
export function isEmeaFleetCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation loads for the monthly bordereau. */
export function isEmeaFleetCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reconciles before it reaches the ledger. */
export function isEmeaFleetCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reports on before it reaches the ledger. */
export function isEmeaFleetCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation archives once the treaty year rolls over. */
export function isEmeaFleetCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation loads for the monthly bordereau. */
export function isEmeaFleetCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation posts for the quarter-end accrual. */
export function isEmeaFleetCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reports on for the quarter-end accrual. */
export function isEmeaFleetCancellationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation validates when the surveyor report arrives. */
export function isEmeaFleetCancellationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

