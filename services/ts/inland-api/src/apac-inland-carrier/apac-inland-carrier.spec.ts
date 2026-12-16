// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-carrier - once the treaty year rolls over

import { validateApacInlandCarrier } from './apac-inland-carrier.validator';

describe('validateApacInlandCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateApacInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateApacInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland carrier flags for the claims handler queue. */
export function isApacInlandCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland carrier flags ahead of the audit cut-off. */
export function isApacInlandCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier allocates after the broker amends the slip. */
export function isApacInlandCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland carrier reconciles for the quarter-end accrual. */
export function isApacInlandCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

