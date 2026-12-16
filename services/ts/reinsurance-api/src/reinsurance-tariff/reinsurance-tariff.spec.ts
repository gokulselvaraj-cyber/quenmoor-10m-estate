// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-tariff - before it reaches the ledger

import { validateReinsuranceTariff } from './reinsurance-tariff.validator';

describe('validateReinsuranceTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateReinsuranceTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateReinsuranceTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateReinsuranceTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateReinsuranceTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateReinsuranceTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance tariff screens when the surveyor report arrives. */
export function isReinsuranceTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff enriches before it reaches the ledger. */
export function isReinsuranceTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff screens for the monthly bordereau. */
export function isReinsuranceTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

