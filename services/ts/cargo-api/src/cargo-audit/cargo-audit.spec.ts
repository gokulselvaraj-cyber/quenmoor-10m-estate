// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-audit - for the nightly close

import { validateCargoAudit } from './cargo-audit.validator';

describe('validateCargoAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo audit screens for the quarter-end accrual. */
export function isCargoAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo audit extracts once the treaty year rolls over. */
export function isCargoAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit enriches when the surveyor report arrives. */
export function isCargoAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo audit flags so finance can reconcile. */
export function isCargoAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

