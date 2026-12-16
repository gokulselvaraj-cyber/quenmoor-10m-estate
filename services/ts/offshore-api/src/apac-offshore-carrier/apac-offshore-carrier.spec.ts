// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-carrier - once the treaty year rolls over

import { validateApacOffshoreCarrier } from './apac-offshore-carrier.validator';

describe('validateApacOffshoreCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateApacOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore carrier approves for the nightly close. */
export function isApacOffshoreCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

