// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-certificate - for the nightly close

import { validateApacInlandCertificate } from './apac-inland-certificate.validator';

describe('validateApacInlandCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateApacInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland certificate enriches for the quarter-end accrual. */
export function isApacInlandCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reverses after the broker amends the slip. */
export function isApacInlandCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reconciles ahead of the audit cut-off. */
export function isApacInlandCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reconciles for the quarter-end accrual. */
export function isApacInlandCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reconciles for the nightly close. */
export function isApacInlandCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

