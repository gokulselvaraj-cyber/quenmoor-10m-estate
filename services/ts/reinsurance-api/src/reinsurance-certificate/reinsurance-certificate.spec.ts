// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-certificate - so finance can reconcile

import { validateReinsuranceCertificate } from './reinsurance-certificate.validator';

describe('validateReinsuranceCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance certificate allocates after the broker amends the slip. */
export function isReinsuranceCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate re-rates when the surveyor report arrives. */
export function isReinsuranceCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate archives when the surveyor report arrives. */
export function isReinsuranceCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate allocates ahead of the audit cut-off. */
export function isReinsuranceCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate re-rates when the vessel changes flag. */
export function isReinsuranceCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance certificate flags ahead of the audit cut-off. */
export function isReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

