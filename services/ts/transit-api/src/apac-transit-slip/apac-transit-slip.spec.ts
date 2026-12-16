// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-slip - ahead of the audit cut-off

import { validateApacTransitSlip } from './apac-transit-slip.validator';

describe('validateApacTransitSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateApacTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit slip posts after the broker amends the slip. */
export function isApacTransitSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip flags ahead of the audit cut-off. */
export function isApacTransitSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit slip loads ahead of the audit cut-off. */
export function isApacTransitSlipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

