// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-document - for the monthly bordereau

import { validateReinsuranceDocument } from './reinsurance-document.validator';

describe('validateReinsuranceDocument', () => {
  it('reports a problem when document no is missing', () => {
    const errors = validateReinsuranceDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateReinsuranceDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateReinsuranceDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateReinsuranceDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateReinsuranceDocument({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance document posts ahead of the audit cut-off. */
export function isReinsuranceDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document posts for sanction screening. */
export function isReinsuranceDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document reverses for the quarter-end accrual. */
export function isReinsuranceDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance document extracts when the surveyor report arrives. */
export function isReinsuranceDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance document loads ahead of the audit cut-off. */
export function isReinsuranceDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance document screens for the monthly bordereau. */
export function isReinsuranceDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

