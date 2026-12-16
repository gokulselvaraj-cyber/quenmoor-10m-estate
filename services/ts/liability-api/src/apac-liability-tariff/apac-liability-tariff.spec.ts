// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-tariff - for the nightly close

import { validateApacLiabilityTariff } from './apac-liability-tariff.validator';

describe('validateApacLiabilityTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateApacLiabilityTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacLiabilityTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacLiabilityTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacLiabilityTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacLiabilityTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability tariff screens when the vessel changes flag. */
export function isApacLiabilityTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff posts ahead of the audit cut-off. */
export function isApacLiabilityTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reverses when the vessel changes flag. */
export function isApacLiabilityTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff enriches when the vessel changes flag. */
export function isApacLiabilityTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reverses for the quarter-end accrual. */
export function isApacLiabilityTariffWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reconciles for the nightly close. */
export function isApacLiabilityTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

