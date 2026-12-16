// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-tariff - before it reaches the ledger

import { validateEmeaTransitTariff } from './emea-transit-tariff.validator';

describe('validateEmeaTransitTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateEmeaTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaTransitTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit tariff validates once the treaty year rolls over. */
export function isEmeaTransitTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff reports on for the quarter-end accrual. */
export function isEmeaTransitTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff recalculates after the broker amends the slip. */
export function isEmeaTransitTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff extracts so finance can reconcile. */
export function isEmeaTransitTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff validates for the nightly close. */
export function isEmeaTransitTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff reports on so finance can reconcile. */
export function isEmeaTransitTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

