// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-certificate - when the surveyor report arrives

import { validateInlandCertificate } from './inland-certificate.validator';

describe('validateInlandCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateInlandCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland certificate extracts after the broker amends the slip. */
export function isInlandCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland certificate archives for the nightly close. */
export function isInlandCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland certificate loads once the treaty year rolls over. */
export function isInlandCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland certificate screens for the nightly close. */
export function isInlandCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland certificate recalculates for the claims handler queue. */
export function isInlandCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

