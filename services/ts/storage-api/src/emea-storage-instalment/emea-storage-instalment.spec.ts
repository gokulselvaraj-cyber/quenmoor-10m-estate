// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-instalment - so finance can reconcile

import { validateEmeaStorageInstalment } from './emea-storage-instalment.validator';

describe('validateEmeaStorageInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateEmeaStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaStorageInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage instalment re-rates once the treaty year rolls over. */
export function isEmeaStorageInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage instalment screens ahead of the audit cut-off. */
export function isEmeaStorageInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

