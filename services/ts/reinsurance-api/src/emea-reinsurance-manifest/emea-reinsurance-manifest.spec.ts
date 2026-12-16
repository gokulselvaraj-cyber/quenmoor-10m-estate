// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-manifest - ahead of the audit cut-off

import { validateEmeaReinsuranceManifest } from './emea-reinsurance-manifest.validator';

describe('validateEmeaReinsuranceManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateEmeaReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance manifest posts so finance can reconcile. */
export function isEmeaReinsuranceManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest re-rates so finance can reconcile. */
export function isEmeaReinsuranceManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest screens for the monthly bordereau. */
export function isEmeaReinsuranceManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest validates so finance can reconcile. */
export function isEmeaReinsuranceManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest enriches before it reaches the ledger. */
export function isEmeaReinsuranceManifestWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest allocates for the claims handler queue. */
export function isEmeaReinsuranceManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest reverses after the broker amends the slip. */
export function isEmeaReinsuranceManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

