// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-retrocession - for the claims handler queue

import { validateStorageRetrocession } from './storage-retrocession.validator';

describe('validateStorageRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateStorageRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateStorageRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateStorageRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateStorageRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateStorageRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage retrocession loads before it reaches the ledger. */
export function isStorageRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession extracts so finance can reconcile. */
export function isStorageRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage retrocession reconciles ahead of the audit cut-off. */
export function isStorageRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage retrocession re-rates for the claims handler queue. */
export function isStorageRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage retrocession approves for the claims handler queue. */
export function isStorageRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

