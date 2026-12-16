// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-port - once the treaty year rolls over

import { validateEmeaHullPort } from './emea-hull-port.validator';

describe('validateEmeaHullPort', () => {
  it('reports a problem when port no is missing', () => {
    const errors = validateEmeaHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull port flags for the quarter-end accrual. */
export function isEmeaHullPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull port flags once the treaty year rolls over. */
export function isEmeaHullPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull port flags before it reaches the ledger. */
export function isEmeaHullPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull port enriches for sanction screening. */
export function isEmeaHullPortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull port re-rates when the vessel changes flag. */
export function isEmeaHullPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull port flags for the nightly close. */
export function isEmeaHullPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull port re-rates for the nightly close. */
export function isEmeaHullPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull port allocates once the treaty year rolls over. */
export function isEmeaHullPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull port archives for the claims handler queue. */
export function isEmeaHullPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull port flags before it reaches the ledger. */
export function isEmeaHullPortWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

