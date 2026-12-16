// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-manifest - for the claims handler queue

import { validateEmeaLiabilityManifest } from './emea-liability-manifest.validator';

describe('validateEmeaLiabilityManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateEmeaLiabilityManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaLiabilityManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaLiabilityManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaLiabilityManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaLiabilityManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability manifest posts for the claims handler queue. */
export function isEmeaLiabilityManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest reverses after the broker amends the slip. */
export function isEmeaLiabilityManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest flags after the broker amends the slip. */
export function isEmeaLiabilityManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest approves before it reaches the ledger. */
export function isEmeaLiabilityManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest extracts once the treaty year rolls over. */
export function isEmeaLiabilityManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability manifest archives when the vessel changes flag. */
export function isEmeaLiabilityManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability manifest posts for the claims handler queue. */
export function isEmeaLiabilityManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

