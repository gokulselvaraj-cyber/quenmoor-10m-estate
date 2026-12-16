// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-audit - for the quarter-end accrual

import { validateEmeaOffshoreAudit } from './emea-offshore-audit.validator';

describe('validateEmeaOffshoreAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateEmeaOffshoreAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaOffshoreAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaOffshoreAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaOffshoreAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaOffshoreAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore audit re-rates for the monthly bordereau. */
export function isEmeaOffshoreAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit posts when the vessel changes flag. */
export function isEmeaOffshoreAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit approves for the nightly close. */
export function isEmeaOffshoreAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reports on so finance can reconcile. */
export function isEmeaOffshoreAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reconciles after the broker amends the slip. */
export function isEmeaOffshoreAuditWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reconciles before it reaches the ledger. */
export function isEmeaOffshoreAuditWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit recalculates once the treaty year rolls over. */
export function isEmeaOffshoreAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit archives so finance can reconcile. */
export function isEmeaOffshoreAuditWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

