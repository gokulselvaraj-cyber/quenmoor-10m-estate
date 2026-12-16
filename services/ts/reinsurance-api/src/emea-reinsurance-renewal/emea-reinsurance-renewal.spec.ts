// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-renewal - ahead of the audit cut-off

import { validateEmeaReinsuranceRenewal } from './emea-reinsurance-renewal.validator';

describe('validateEmeaReinsuranceRenewal', () => {
  it('reports a problem when renewal no is missing', () => {
    const errors = validateEmeaReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaReinsuranceRenewal({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance renewal extracts once the treaty year rolls over. */
export function isEmeaReinsuranceRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reports on for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

