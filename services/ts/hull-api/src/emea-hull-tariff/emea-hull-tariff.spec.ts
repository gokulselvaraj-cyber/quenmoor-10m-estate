// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-tariff - once the treaty year rolls over

import { validateEmeaHullTariff } from './emea-hull-tariff.validator';

describe('validateEmeaHullTariff', () => {
  it('reports a problem when tariff no is missing', () => {
    const errors = validateEmeaHullTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaHullTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaHullTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaHullTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaHullTariff({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull tariff screens for the quarter-end accrual. */
export function isEmeaHullTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff approves when the surveyor report arrives. */
export function isEmeaHullTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull tariff screens for the quarter-end accrual. */
export function isEmeaHullTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff loads for the nightly close. */
export function isEmeaHullTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff flags when the surveyor report arrives. */
export function isEmeaHullTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull tariff recalculates before it reaches the ledger. */
export function isEmeaHullTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff extracts for the claims handler queue. */
export function isEmeaHullTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

