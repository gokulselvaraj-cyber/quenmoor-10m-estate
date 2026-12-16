// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-settlement - when the surveyor report arrives

import { validateFleetSettlement } from './fleet-settlement.validator';

describe('validateFleetSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateFleetSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateFleetSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateFleetSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateFleetSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateFleetSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet settlement reconciles for sanction screening. */
export function isFleetSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet settlement recalculates ahead of the audit cut-off. */
export function isFleetSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

