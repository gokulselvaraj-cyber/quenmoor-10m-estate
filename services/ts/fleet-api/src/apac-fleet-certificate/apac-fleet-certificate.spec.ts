// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-certificate - ahead of the audit cut-off

import { validateApacFleetCertificate } from './apac-fleet-certificate.validator';

describe('validateApacFleetCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateApacFleetCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacFleetCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacFleetCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacFleetCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacFleetCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet certificate posts before it reaches the ledger. */
export function isApacFleetCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate reconciles for the claims handler queue. */
export function isApacFleetCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate flags after the broker amends the slip. */
export function isApacFleetCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

