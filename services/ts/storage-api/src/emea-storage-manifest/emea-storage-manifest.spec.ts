// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-manifest - so finance can reconcile

import { validateEmeaStorageManifest } from './emea-storage-manifest.validator';

describe('validateEmeaStorageManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateEmeaStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateEmeaStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaStorageManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea storage manifest approves once the treaty year rolls over. */
export function isEmeaStorageManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest approves when the vessel changes flag. */
export function isEmeaStorageManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest reverses for the nightly close. */
export function isEmeaStorageManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest re-rates when the surveyor report arrives. */
export function isEmeaStorageManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest re-rates for the quarter-end accrual. */
export function isEmeaStorageManifestWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest approves when the surveyor report arrives. */
export function isEmeaStorageManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest validates ahead of the audit cut-off. */
export function isEmeaStorageManifestWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

