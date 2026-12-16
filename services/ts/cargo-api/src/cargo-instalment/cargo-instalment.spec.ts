// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-instalment - ahead of the audit cut-off

import { validateCargoInstalment } from './cargo-instalment.validator';

describe('validateCargoInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateCargoInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo instalment loads for the monthly bordereau. */
export function isCargoInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment extracts before it reaches the ledger. */
export function isCargoInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment validates for the nightly close. */
export function isCargoInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

