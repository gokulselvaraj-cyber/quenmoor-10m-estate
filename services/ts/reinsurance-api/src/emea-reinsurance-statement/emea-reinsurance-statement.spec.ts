// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-statement - once the treaty year rolls over

import { validateEmeaReinsuranceStatement } from './emea-reinsurance-statement.validator';

describe('validateEmeaReinsuranceStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateEmeaReinsuranceStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaReinsuranceStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaReinsuranceStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaReinsuranceStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaReinsuranceStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance statement validates for sanction screening. */
export function isEmeaReinsuranceStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement validates once the treaty year rolls over. */
export function isEmeaReinsuranceStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement approves before it reaches the ledger. */
export function isEmeaReinsuranceStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement validates when the vessel changes flag. */
export function isEmeaReinsuranceStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement flags before it reaches the ledger. */
export function isEmeaReinsuranceStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement enriches when the vessel changes flag. */
export function isEmeaReinsuranceStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement extracts for the quarter-end accrual. */
export function isEmeaReinsuranceStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement recalculates before it reaches the ledger. */
export function isEmeaReinsuranceStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement reverses for the quarter-end accrual. */
export function isEmeaReinsuranceStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

