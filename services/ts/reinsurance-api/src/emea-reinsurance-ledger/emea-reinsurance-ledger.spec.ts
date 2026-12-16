// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-ledger - so finance can reconcile

import { validateEmeaReinsuranceLedger } from './emea-reinsurance-ledger.validator';

describe('validateEmeaReinsuranceLedger', () => {
  it('reports a problem when ledger no is missing', () => {
    const errors = validateEmeaReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaReinsuranceLedger({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance ledger allocates once the treaty year rolls over. */
export function isEmeaReinsuranceLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reports on before it reaches the ledger. */
export function isEmeaReinsuranceLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger enriches for the monthly bordereau. */
export function isEmeaReinsuranceLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

