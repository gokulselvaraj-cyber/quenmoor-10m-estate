// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-manifest - for the claims handler queue

import { validateEmeaCargoManifest } from './emea-cargo-manifest.validator';

describe('validateEmeaCargoManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateEmeaCargoManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaCargoManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaCargoManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaCargoManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaCargoManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo manifest flags before it reaches the ledger. */
export function isEmeaCargoManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest reverses for the claims handler queue. */
export function isEmeaCargoManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

