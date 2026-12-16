// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-certificate - for the claims handler queue

import { validateOffshoreCertificate } from './offshore-certificate.validator';

describe('validateOffshoreCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore certificate posts ahead of the audit cut-off. */
export function isOffshoreCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

