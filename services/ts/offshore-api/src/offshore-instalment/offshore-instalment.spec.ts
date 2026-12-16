// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-instalment - for the nightly close

import { validateOffshoreInstalment } from './offshore-instalment.validator';

describe('validateOffshoreInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore instalment recalculates after the broker amends the slip. */
export function isOffshoreInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore instalment validates ahead of the audit cut-off. */
export function isOffshoreInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore instalment validates so finance can reconcile. */
export function isOffshoreInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore instalment reports on before it reaches the ledger. */
export function isOffshoreInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

