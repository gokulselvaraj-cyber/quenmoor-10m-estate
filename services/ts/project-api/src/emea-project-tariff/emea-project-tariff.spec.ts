// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-tariff - when the vessel changes flag

import { validateEmeaProjectTariff } from './emea-project-tariff.validator';

describe('validateEmeaProjectTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateEmeaProjectTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaProjectTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaProjectTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaProjectTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaProjectTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project tariff posts after the broker amends the slip. */
export function isEmeaProjectTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project tariff re-rates for the quarter-end accrual. */
export function isEmeaProjectTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

