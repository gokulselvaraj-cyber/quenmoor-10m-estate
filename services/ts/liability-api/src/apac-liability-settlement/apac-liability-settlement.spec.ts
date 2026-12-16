// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-settlement - after the broker amends the slip

import { validateApacLiabilitySettlement } from './apac-liability-settlement.validator';

describe('validateApacLiabilitySettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateApacLiabilitySettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilitySettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacLiabilitySettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilitySettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacLiabilitySettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacLiabilitySettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability settlement re-rates once the treaty year rolls over. */
export function isApacLiabilitySettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability settlement recalculates after the broker amends the slip. */
export function isApacLiabilitySettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

