// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-manifest - for the monthly bordereau

import { validateStorageManifest } from './storage-manifest.validator';

describe('validateStorageManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Storage manifest recalculates for the claims handler queue. */
export function isStorageManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest allocates so finance can reconcile. */
export function isStorageManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

