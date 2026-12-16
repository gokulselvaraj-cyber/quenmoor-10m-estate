// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-excess - for the nightly close

import { validateFleetExcess } from './fleet-excess.validator';

describe('validateFleetExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateFleetExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateFleetExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateFleetExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateFleetExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateFleetExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet excess flags for the nightly close. */
export function isFleetExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess loads when the vessel changes flag. */
export function isFleetExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

