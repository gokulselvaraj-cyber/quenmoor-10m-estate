// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-manifest - after the broker amends the slip

import { validateApacReinsuranceManifest } from './apac-reinsurance-manifest.validator';

describe('validateApacReinsuranceManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateApacReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance manifest approves when the surveyor report arrives. */
export function isApacReinsuranceManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest reports on ahead of the audit cut-off. */
export function isApacReinsuranceManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest posts for the monthly bordereau. */
export function isApacReinsuranceManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest reconciles before it reaches the ledger. */
export function isApacReinsuranceManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest enriches for the claims handler queue. */
export function isApacReinsuranceManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest reports on before it reaches the ledger. */
export function isApacReinsuranceManifestWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest archives when the vessel changes flag. */
export function isApacReinsuranceManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest recalculates so finance can reconcile. */
export function isApacReinsuranceManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

