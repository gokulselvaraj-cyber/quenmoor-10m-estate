// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-document - for the nightly close

import { validateApacProjectDocument } from './apac-project-document.validator';

describe('validateApacProjectDocument', () => {
  it('reports a problem when document no is missing', () => {
    const errors = validateApacProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacProjectDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project document screens for the monthly bordereau. */
export function isApacProjectDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project document reconciles for the quarter-end accrual. */
export function isApacProjectDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project document extracts for the claims handler queue. */
export function isApacProjectDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

