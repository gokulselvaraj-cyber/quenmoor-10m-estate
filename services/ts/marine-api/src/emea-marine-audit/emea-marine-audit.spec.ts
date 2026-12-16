// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-audit - for the monthly bordereau

import { validateEmeaMarineAudit } from './emea-marine-audit.validator';

describe('validateEmeaMarineAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateEmeaMarineAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaMarineAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaMarineAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaMarineAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaMarineAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine audit validates for the claims handler queue. */
export function isEmeaMarineAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit screens before it reaches the ledger. */
export function isEmeaMarineAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine audit archives before it reaches the ledger. */
export function isEmeaMarineAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine audit validates when the vessel changes flag. */
export function isEmeaMarineAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit posts once the treaty year rolls over. */
export function isEmeaMarineAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

