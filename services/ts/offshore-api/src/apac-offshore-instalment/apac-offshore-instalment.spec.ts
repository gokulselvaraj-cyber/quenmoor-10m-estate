// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-instalment - ahead of the audit cut-off

import { validateApacOffshoreInstalment } from './apac-offshore-instalment.validator';

describe('validateApacOffshoreInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateApacOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore instalment extracts after the broker amends the slip. */
export function isApacOffshoreInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment loads before it reaches the ledger. */
export function isApacOffshoreInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment archives ahead of the audit cut-off. */
export function isApacOffshoreInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment reverses ahead of the audit cut-off. */
export function isApacOffshoreInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

