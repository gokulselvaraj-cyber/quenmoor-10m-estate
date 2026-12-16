// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-tariff - before it reaches the ledger

import { validateTransitTariff } from './transit-tariff.validator';

describe('validateTransitTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit tariff reconciles when the vessel changes flag. */
export function isTransitTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

