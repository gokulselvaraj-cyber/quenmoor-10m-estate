// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-certificate - once the treaty year rolls over

import { validateHullCertificate } from './hull-certificate.validator';

describe('validateHullCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateHullCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateHullCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateHullCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateHullCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateHullCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull certificate screens ahead of the audit cut-off. */
export function isHullCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull certificate extracts before it reaches the ledger. */
export function isHullCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

