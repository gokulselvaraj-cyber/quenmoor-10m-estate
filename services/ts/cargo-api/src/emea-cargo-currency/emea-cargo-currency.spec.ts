// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-currency - before it reaches the ledger

import { validateEmeaCargoCurrency } from './emea-cargo-currency.validator';

describe('validateEmeaCargoCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaCargoCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaCargoCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaCargoCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaCargoCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaCargoCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo currency screens for the claims handler queue. */
export function isEmeaCargoCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo currency recalculates when the vessel changes flag. */
export function isEmeaCargoCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo currency reverses before it reaches the ledger. */
export function isEmeaCargoCurrencyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo currency re-rates once the treaty year rolls over. */
export function isEmeaCargoCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

