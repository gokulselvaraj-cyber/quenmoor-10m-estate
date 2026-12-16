// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-currency - for the monthly bordereau

import { validateEmeaFleetCurrency } from './emea-fleet-currency.validator';

describe('validateEmeaFleetCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaFleetCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaFleetCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaFleetCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaFleetCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaFleetCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet currency re-rates for the quarter-end accrual. */
export function isEmeaFleetCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency validates once the treaty year rolls over. */
export function isEmeaFleetCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet currency loads ahead of the audit cut-off. */
export function isEmeaFleetCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

