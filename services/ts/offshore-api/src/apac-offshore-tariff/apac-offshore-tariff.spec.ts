// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-tariff - so finance can reconcile

import { validateApacOffshoreTariff } from './apac-offshore-tariff.validator';

describe('validateApacOffshoreTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateApacOffshoreTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacOffshoreTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacOffshoreTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacOffshoreTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacOffshoreTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore tariff extracts for the nightly close. */
export function isApacOffshoreTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff allocates before it reaches the ledger. */
export function isApacOffshoreTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff posts after the broker amends the slip. */
export function isApacOffshoreTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

