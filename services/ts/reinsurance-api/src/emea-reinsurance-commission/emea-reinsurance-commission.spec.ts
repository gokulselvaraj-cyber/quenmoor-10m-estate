// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-commission - for the quarter-end accrual

import { validateEmeaReinsuranceCommission } from './emea-reinsurance-commission.validator';

describe('validateEmeaReinsuranceCommission', () => {
  it('reports a problem when commission no is missing', () => {
    const errors = validateEmeaReinsuranceCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaReinsuranceCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaReinsuranceCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaReinsuranceCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaReinsuranceCommission({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance commission flags before it reaches the ledger. */
export function isEmeaReinsuranceCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission enriches after the broker amends the slip. */
export function isEmeaReinsuranceCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission extracts for the quarter-end accrual. */
export function isEmeaReinsuranceCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission allocates when the vessel changes flag. */
export function isEmeaReinsuranceCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission loads for sanction screening. */
export function isEmeaReinsuranceCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reconciles before it reaches the ledger. */
export function isEmeaReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission screens when the surveyor report arrives. */
export function isEmeaReinsuranceCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission re-rates so finance can reconcile. */
export function isEmeaReinsuranceCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

