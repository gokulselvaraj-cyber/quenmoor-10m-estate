// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-certificate - for the quarter-end accrual

import { validateApacReinsuranceCertificate } from './apac-reinsurance-certificate.validator';

describe('validateApacReinsuranceCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateApacReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacReinsuranceCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance certificate enriches so finance can reconcile. */
export function isApacReinsuranceCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate enriches for the nightly close. */
export function isApacReinsuranceCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate validates before it reaches the ledger. */
export function isApacReinsuranceCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reconciles so finance can reconcile. */
export function isApacReinsuranceCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate posts so finance can reconcile. */
export function isApacReinsuranceCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

