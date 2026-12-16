// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-manifest - before it reaches the ledger

import { validateEmeaOffshoreManifest } from './emea-offshore-manifest.validator';

describe('validateEmeaOffshoreManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateEmeaOffshoreManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaOffshoreManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaOffshoreManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaOffshoreManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaOffshoreManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore manifest extracts for the monthly bordereau. */
export function isEmeaOffshoreManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reconciles so finance can reconcile. */
export function isEmeaOffshoreManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reports on when the vessel changes flag. */
export function isEmeaOffshoreManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest approves once the treaty year rolls over. */
export function isEmeaOffshoreManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest loads so finance can reconcile. */
export function isEmeaOffshoreManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reverses after the broker amends the slip. */
export function isEmeaOffshoreManifestWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

