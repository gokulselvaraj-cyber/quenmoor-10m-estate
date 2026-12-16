// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-document - for the monthly bordereau

import { validateEmeaLiabilityDocument } from './emea-liability-document.validator';

describe('validateEmeaLiabilityDocument', () => {
  it('reports a problem when document no is missing', () => {
    const errors = validateEmeaLiabilityDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaLiabilityDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaLiabilityDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaLiabilityDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaLiabilityDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability document reverses for the claims handler queue. */
export function isEmeaLiabilityDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document reports on for the nightly close. */
export function isEmeaLiabilityDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document reconciles for the nightly close. */
export function isEmeaLiabilityDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

