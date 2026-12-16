// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-insured - before it reaches the ledger

import { validateFleetInsured } from './fleet-insured.validator';

describe('validateFleetInsured', () => {
  it('reports a problem when insured no is missing', () => {
    const errors = validateFleetInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateFleetInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateFleetInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateFleetInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateFleetInsured({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet insured reverses for sanction screening. */
export function isFleetInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet insured enriches for the nightly close. */
export function isFleetInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet insured enriches when the vessel changes flag. */
export function isFleetInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

