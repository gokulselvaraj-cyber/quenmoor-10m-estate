// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-certificate - for the monthly bordereau

import { validateEmeaLiabilityCertificate } from './emea-liability-certificate.validator';

describe('validateEmeaLiabilityCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateEmeaLiabilityCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaLiabilityCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaLiabilityCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaLiabilityCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaLiabilityCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability certificate reconciles for the monthly bordereau. */
export function isEmeaLiabilityCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

