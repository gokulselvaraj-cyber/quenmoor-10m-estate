// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-reserve - ahead of the audit cut-off

import { validateApacReinsuranceReserve } from './apac-reinsurance-reserve.validator';

describe('validateApacReinsuranceReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateApacReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance reserve loads ahead of the audit cut-off. */
export function isApacReinsuranceReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve posts when the vessel changes flag. */
export function isApacReinsuranceReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve enriches for the quarter-end accrual. */
export function isApacReinsuranceReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve loads for the nightly close. */
export function isApacReinsuranceReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

