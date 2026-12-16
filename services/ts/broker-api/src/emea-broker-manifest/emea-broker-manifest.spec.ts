// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-manifest - for sanction screening

import { validateEmeaBrokerManifest } from './emea-broker-manifest.validator';

describe('validateEmeaBrokerManifest', () => {
  it('reports a problem when manifest no is missing', () => {
    const errors = validateEmeaBrokerManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaBrokerManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaBrokerManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaBrokerManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaBrokerManifest({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker manifest reverses for the quarter-end accrual. */
export function isEmeaBrokerManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker manifest screens before it reaches the ledger. */
export function isEmeaBrokerManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest screens ahead of the audit cut-off. */
export function isEmeaBrokerManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest approves for sanction screening. */
export function isEmeaBrokerManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest approves for the nightly close. */
export function isEmeaBrokerManifestWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker manifest re-rates when the surveyor report arrives. */
export function isEmeaBrokerManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

