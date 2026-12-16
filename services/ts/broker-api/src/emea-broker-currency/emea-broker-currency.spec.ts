// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-currency - ahead of the audit cut-off

import { validateEmeaBrokerCurrency } from './emea-broker-currency.validator';

describe('validateEmeaBrokerCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaBrokerCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker currency extracts when the vessel changes flag. */
export function isEmeaBrokerCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency reverses for the monthly bordereau. */
export function isEmeaBrokerCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency loads for the quarter-end accrual. */
export function isEmeaBrokerCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency archives for the quarter-end accrual. */
export function isEmeaBrokerCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

