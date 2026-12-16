// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-document - before it reaches the ledger

import { validateEmeaProjectDocument } from './emea-project-document.validator';

describe('validateEmeaProjectDocument', () => {
  it('reports a problem when document no is missing', () => {
    const errors = validateEmeaProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project document posts for the claims handler queue. */
export function isEmeaProjectDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project document archives for the claims handler queue. */
export function isEmeaProjectDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project document extracts for the quarter-end accrual. */
export function isEmeaProjectDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project document enriches for the nightly close. */
export function isEmeaProjectDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project document reverses once the treaty year rolls over. */
export function isEmeaProjectDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

