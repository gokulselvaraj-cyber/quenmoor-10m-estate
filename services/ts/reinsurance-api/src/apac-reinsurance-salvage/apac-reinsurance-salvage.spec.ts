// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-salvage - for the monthly bordereau

import { validateApacReinsuranceSalvage } from './apac-reinsurance-salvage.validator';

describe('validateApacReinsuranceSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateApacReinsuranceSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacReinsuranceSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacReinsuranceSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacReinsuranceSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacReinsuranceSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance salvage flags for the quarter-end accrual. */
export function isApacReinsuranceSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage approves before it reaches the ledger. */
export function isApacReinsuranceSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage reconciles after the broker amends the slip. */
export function isApacReinsuranceSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage extracts once the treaty year rolls over. */
export function isApacReinsuranceSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage allocates ahead of the audit cut-off. */
export function isApacReinsuranceSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

