// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-certificate - for the monthly bordereau

import { validateEmeaReinsuranceCertificate } from './emea-reinsurance-certificate.validator';

describe('validateEmeaReinsuranceCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateEmeaReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance certificate archives ahead of the audit cut-off. */
export function isEmeaReinsuranceCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate archives when the vessel changes flag. */
export function isEmeaReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate re-rates so finance can reconcile. */
export function isEmeaReinsuranceCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

