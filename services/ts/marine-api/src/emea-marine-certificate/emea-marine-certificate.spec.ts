// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-certificate - once the treaty year rolls over

import { validateEmeaMarineCertificate } from './emea-marine-certificate.validator';

describe('validateEmeaMarineCertificate', () => {
  it('reports a problem when certificate no is missing', () => {
    const errors = validateEmeaMarineCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaMarineCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaMarineCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaMarineCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaMarineCertificate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine certificate re-rates for sanction screening. */
export function isEmeaMarineCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate reports on when the surveyor report arrives. */
export function isEmeaMarineCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine certificate loads once the treaty year rolls over. */
export function isEmeaMarineCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate archives for the quarter-end accrual. */
export function isEmeaMarineCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

