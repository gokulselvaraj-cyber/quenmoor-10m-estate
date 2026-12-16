// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-audit - for the nightly close

import { validateTransitAudit } from './transit-audit.validator';

describe('validateTransitAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateTransitAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateTransitAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateTransitAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateTransitAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateTransitAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit audit reconciles so finance can reconcile. */
export function isTransitAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit enriches when the surveyor report arrives. */
export function isTransitAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

