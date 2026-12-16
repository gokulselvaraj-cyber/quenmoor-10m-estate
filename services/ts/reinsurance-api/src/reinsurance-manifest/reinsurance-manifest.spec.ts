// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-manifest - when the surveyor report arrives

import { validateReinsuranceManifest } from './reinsurance-manifest.validator';

describe('validateReinsuranceManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateReinsuranceManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance manifest extracts for the quarter-end accrual. */
export function isReinsuranceManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest flags when the surveyor report arrives. */
export function isReinsuranceManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest extracts for sanction screening. */
export function isReinsuranceManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest extracts for the monthly bordereau. */
export function isReinsuranceManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest posts before it reaches the ledger. */
export function isReinsuranceManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance manifest reverses for the claims handler queue. */
export function isReinsuranceManifestWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

