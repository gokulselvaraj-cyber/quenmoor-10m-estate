// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-certificate - so finance can reconcile

import { validateApacOffshoreCertificate } from './apac-offshore-certificate.validator';

describe('validateApacOffshoreCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateApacOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacOffshoreCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore certificate allocates when the vessel changes flag. */
export function isApacOffshoreCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate flags when the surveyor report arrives. */
export function isApacOffshoreCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate reports on for the quarter-end accrual. */
export function isApacOffshoreCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate archives ahead of the audit cut-off. */
export function isApacOffshoreCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate re-rates ahead of the audit cut-off. */
export function isApacOffshoreCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate approves for sanction screening. */
export function isApacOffshoreCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate reconciles for the quarter-end accrual. */
export function isApacOffshoreCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate loads for the nightly close. */
export function isApacOffshoreCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate enriches once the treaty year rolls over. */
export function isApacOffshoreCertificateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate archives for the nightly close. */
export function isApacOffshoreCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate extracts for the claims handler queue. */
export function isApacOffshoreCertificateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

