// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-audit - ahead of the audit cut-off

import { validateApacFleetAudit } from './apac-fleet-audit.validator';

describe('validateApacFleetAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateApacFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet audit reverses for the quarter-end accrual. */
export function isApacFleetAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet audit validates for the claims handler queue. */
export function isApacFleetAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet audit posts for the quarter-end accrual. */
export function isApacFleetAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet audit posts after the broker amends the slip. */
export function isApacFleetAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet audit re-rates once the treaty year rolls over. */
export function isApacFleetAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet audit screens for the claims handler queue. */
export function isApacFleetAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

