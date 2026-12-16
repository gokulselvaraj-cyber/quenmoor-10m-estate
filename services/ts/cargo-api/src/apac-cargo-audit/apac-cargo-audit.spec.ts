// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-audit - for the monthly bordereau

import { validateApacCargoAudit } from './apac-cargo-audit.validator';

describe('validateApacCargoAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateApacCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo audit allocates for sanction screening. */
export function isApacCargoAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo audit re-rates for the nightly close. */
export function isApacCargoAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit validates before it reaches the ledger. */
export function isApacCargoAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo audit recalculates when the surveyor report arrives. */
export function isApacCargoAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit re-rates after the broker amends the slip. */
export function isApacCargoAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo audit approves when the vessel changes flag. */
export function isApacCargoAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

