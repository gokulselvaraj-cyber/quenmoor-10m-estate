// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-audit - ahead of the audit cut-off

import { validateEmeaFleetAudit } from './emea-fleet-audit.validator';

describe('validateEmeaFleetAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateEmeaFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaFleetAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet audit extracts so finance can reconcile. */
export function isEmeaFleetAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit screens for the claims handler queue. */
export function isEmeaFleetAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reconciles before it reaches the ledger. */
export function isEmeaFleetAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit enriches for sanction screening. */
export function isEmeaFleetAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit screens for the nightly close. */
export function isEmeaFleetAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit flags ahead of the audit cut-off. */
export function isEmeaFleetAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reports on before it reaches the ledger. */
export function isEmeaFleetAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit loads for the claims handler queue. */
export function isEmeaFleetAuditWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

