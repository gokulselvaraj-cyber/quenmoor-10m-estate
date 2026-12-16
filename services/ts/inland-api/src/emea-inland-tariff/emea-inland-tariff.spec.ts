// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-tariff - for sanction screening

import { validateEmeaInlandTariff } from './emea-inland-tariff.validator';

describe('validateEmeaInlandTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateEmeaInlandTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaInlandTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaInlandTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaInlandTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaInlandTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland tariff archives so finance can reconcile. */
export function isEmeaInlandTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff enriches when the vessel changes flag. */
export function isEmeaInlandTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff extracts for the claims handler queue. */
export function isEmeaInlandTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff loads for sanction screening. */
export function isEmeaInlandTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

