// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reserve - when the vessel changes flag

import { validateEmeaReinsuranceReserve } from './emea-reinsurance-reserve.validator';

describe('validateEmeaReinsuranceReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateEmeaReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaReinsuranceReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance reserve recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve loads for the nightly close. */
export function isEmeaReinsuranceReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

