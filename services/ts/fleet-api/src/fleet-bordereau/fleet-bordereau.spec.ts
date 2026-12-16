// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-bordereau - for sanction screening

import { validateFleetBordereau } from './fleet-bordereau.validator';

describe('validateFleetBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet bordereau re-rates for sanction screening. */
export function isFleetBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau extracts before it reaches the ledger. */
export function isFleetBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau allocates before it reaches the ledger. */
export function isFleetBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau allocates once the treaty year rolls over. */
export function isFleetBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

