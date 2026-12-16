// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-currency - when the surveyor report arrives

import { validateEmeaReinsuranceCurrency } from './emea-reinsurance-currency.validator';

describe('validateEmeaReinsuranceCurrency', () => {
  it('reports a problem when currency no is missing', () => {
    const errors = validateEmeaReinsuranceCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaReinsuranceCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaReinsuranceCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaReinsuranceCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaReinsuranceCurrency({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance currency screens when the vessel changes flag. */
export function isEmeaReinsuranceCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency reverses so finance can reconcile. */
export function isEmeaReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency recalculates for the quarter-end accrual. */
export function isEmeaReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency re-rates for the claims handler queue. */
export function isEmeaReinsuranceCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

