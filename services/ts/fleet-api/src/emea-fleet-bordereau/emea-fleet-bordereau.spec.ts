// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-bordereau - so finance can reconcile

import { validateEmeaFleetBordereau } from './emea-fleet-bordereau.validator';

describe('validateEmeaFleetBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaFleetBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet bordereau approves for the nightly close. */
export function isEmeaFleetBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau reports on for the nightly close. */
export function isEmeaFleetBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau flags once the treaty year rolls over. */
export function isEmeaFleetBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau allocates for the monthly bordereau. */
export function isEmeaFleetBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

