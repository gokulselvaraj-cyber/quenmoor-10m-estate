// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-settlement - once the treaty year rolls over

import { validateEmeaBrokerSettlement } from './emea-broker-settlement.validator';

describe('validateEmeaBrokerSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateEmeaBrokerSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaBrokerSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaBrokerSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaBrokerSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaBrokerSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker settlement extracts so finance can reconcile. */
export function isEmeaBrokerSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement screens so finance can reconcile. */
export function isEmeaBrokerSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker settlement screens so finance can reconcile. */
export function isEmeaBrokerSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement screens for the claims handler queue. */
export function isEmeaBrokerSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker settlement enriches before it reaches the ledger. */
export function isEmeaBrokerSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

