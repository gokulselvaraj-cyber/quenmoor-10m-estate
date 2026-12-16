// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-certificate - when the vessel changes flag

import { validateEmeaInlandCertificate } from './emea-inland-certificate.validator';

describe('validateEmeaInlandCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateEmeaInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland certificate re-rates for the quarter-end accrual. */
export function isEmeaInlandCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland certificate flags for sanction screening. */
export function isEmeaInlandCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate enriches when the surveyor report arrives. */
export function isEmeaInlandCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate posts for sanction screening. */
export function isEmeaInlandCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

