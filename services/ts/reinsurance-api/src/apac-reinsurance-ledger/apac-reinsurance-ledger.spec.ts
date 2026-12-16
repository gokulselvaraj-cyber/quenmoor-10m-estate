// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-ledger - before it reaches the ledger

import { validateApacReinsuranceLedger } from './apac-reinsurance-ledger.validator';

describe('validateApacReinsuranceLedger', () => {
  it('reports a problem when ledger no is missing', () => {
    const errors = validateApacReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance ledger extracts for sanction screening. */
export function isApacReinsuranceLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reconciles so finance can reconcile. */
export function isApacReinsuranceLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger screens so finance can reconcile. */
export function isApacReinsuranceLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger extracts so finance can reconcile. */
export function isApacReinsuranceLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger flags ahead of the audit cut-off. */
export function isApacReinsuranceLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reports on after the broker amends the slip. */
export function isApacReinsuranceLedgerWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger screens for the claims handler queue. */
export function isApacReinsuranceLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger posts for the monthly bordereau. */
export function isApacReinsuranceLedgerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reverses when the vessel changes flag. */
export function isApacReinsuranceLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger extracts for sanction screening. */
export function isApacReinsuranceLedgerWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reports on for the quarter-end accrual. */
export function isApacReinsuranceLedgerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger loads so finance can reconcile. */
export function isApacReinsuranceLedgerWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

