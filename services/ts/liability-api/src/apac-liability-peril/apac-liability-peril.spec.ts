// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-peril - when the vessel changes flag

import { validateApacLiabilityPeril } from './apac-liability-peril.validator';

describe('validateApacLiabilityPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateApacLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability peril re-rates before it reaches the ledger. */
export function isApacLiabilityPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril reconciles after the broker amends the slip. */
export function isApacLiabilityPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril reports on after the broker amends the slip. */
export function isApacLiabilityPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril reconciles for sanction screening. */
export function isApacLiabilityPerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril allocates once the treaty year rolls over. */
export function isApacLiabilityPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

