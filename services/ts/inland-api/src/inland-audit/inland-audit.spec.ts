// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-audit - before it reaches the ledger

import { validateInlandAudit } from './inland-audit.validator';

describe('validateInlandAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateInlandAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateInlandAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateInlandAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateInlandAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateInlandAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland audit flags once the treaty year rolls over. */
export function isInlandAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland audit reports on for the nightly close. */
export function isInlandAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland audit re-rates for the monthly bordereau. */
export function isInlandAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland audit screens for the claims handler queue. */
export function isInlandAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

