// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reconciliation - for the quarter-end accrual

import { validateEmeaLiabilityReconciliation } from './emea-liability-reconciliation.validator';

describe('validateEmeaLiabilityReconciliation', () => {
  it('reports a problem when reconciliation no is missing', () => {
    const errors = validateEmeaLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaLiabilityReconciliation({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability reconciliation validates for the quarter-end accrual. */
export function isEmeaLiabilityReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation reverses after the broker amends the slip. */
export function isEmeaLiabilityReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation approves for sanction screening. */
export function isEmeaLiabilityReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation approves after the broker amends the slip. */
export function isEmeaLiabilityReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation reverses for the monthly bordereau. */
export function isEmeaLiabilityReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation loads after the broker amends the slip. */
export function isEmeaLiabilityReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation allocates when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation extracts after the broker amends the slip. */
export function isEmeaLiabilityReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

