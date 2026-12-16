// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-audit - once the treaty year rolls over

import { validateEmeaBrokerAudit } from './emea-broker-audit.validator';

describe('validateEmeaBrokerAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateEmeaBrokerAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaBrokerAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaBrokerAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaBrokerAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaBrokerAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker audit recalculates after the broker amends the slip. */
export function isEmeaBrokerAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit loads so finance can reconcile. */
export function isEmeaBrokerAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

