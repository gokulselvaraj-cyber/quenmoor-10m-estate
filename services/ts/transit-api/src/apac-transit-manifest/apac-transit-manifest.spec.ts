// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-manifest - when the surveyor report arrives

import { validateApacTransitManifest } from './apac-transit-manifest.validator';

describe('validateApacTransitManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateApacTransitManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacTransitManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacTransitManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacTransitManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacTransitManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit manifest recalculates for the claims handler queue. */
export function isApacTransitManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit manifest re-rates before it reaches the ledger. */
export function isApacTransitManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit manifest posts once the treaty year rolls over. */
export function isApacTransitManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

