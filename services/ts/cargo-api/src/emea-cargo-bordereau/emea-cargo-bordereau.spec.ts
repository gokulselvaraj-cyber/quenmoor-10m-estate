// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-bordereau - when the vessel changes flag

import { validateEmeaCargoBordereau } from './emea-cargo-bordereau.validator';

describe('validateEmeaCargoBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaCargoBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo bordereau screens ahead of the audit cut-off. */
export function isEmeaCargoBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau loads for the quarter-end accrual. */
export function isEmeaCargoBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau validates when the surveyor report arrives. */
export function isEmeaCargoBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau re-rates for the quarter-end accrual. */
export function isEmeaCargoBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau approves for the monthly bordereau. */
export function isEmeaCargoBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau loads ahead of the audit cut-off. */
export function isEmeaCargoBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

