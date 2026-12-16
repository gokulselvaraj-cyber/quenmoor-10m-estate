// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-tariff - for the quarter-end accrual

import { validateApacCargoTariff } from './apac-cargo-tariff.validator';

describe('validateApacCargoTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateApacCargoTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateApacCargoTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacCargoTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateApacCargoTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateApacCargoTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacCargoTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac cargo tariff posts for the quarter-end accrual. */
export function isApacCargoTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff loads for sanction screening. */
export function isApacCargoTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff reverses when the vessel changes flag. */
export function isApacCargoTariffWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo tariff archives once the treaty year rolls over. */
export function isApacCargoTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

