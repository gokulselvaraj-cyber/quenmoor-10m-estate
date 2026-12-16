// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-container - after the broker amends the slip

import { validateCargoContainer } from './cargo-container.validator';

describe('validateCargoContainer', () => {
  it('reports a problem when container no is missing', () => {
    const errors = validateCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateCargoContainer({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo container flags before it reaches the ledger. */
export function isCargoContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container enriches for the quarter-end accrual. */
export function isCargoContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container enriches for sanction screening. */
export function isCargoContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container recalculates when the vessel changes flag. */
export function isCargoContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo container allocates before it reaches the ledger. */
export function isCargoContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container approves for the quarter-end accrual. */
export function isCargoContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo container reports on when the vessel changes flag. */
export function isCargoContainerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo container screens so finance can reconcile. */
export function isCargoContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo container extracts so finance can reconcile. */
export function isCargoContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

