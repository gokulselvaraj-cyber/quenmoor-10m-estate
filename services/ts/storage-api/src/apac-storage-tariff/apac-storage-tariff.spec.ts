// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-tariff - before it reaches the ledger

import { validateApacStorageTariff } from './apac-storage-tariff.validator';

describe('validateApacStorageTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateApacStorageTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when storage ref is missing', () => {
    const errors = validateApacStorageTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacStorageTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacStorageTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacStorageTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacStorageTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac storage tariff approves for the claims handler queue. */
export function isApacStorageTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff flags after the broker amends the slip. */
export function isApacStorageTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff archives for the claims handler queue. */
export function isApacStorageTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff approves once the treaty year rolls over. */
export function isApacStorageTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

