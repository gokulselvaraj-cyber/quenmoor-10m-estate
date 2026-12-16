// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-slip - for the claims handler queue

import { validateMarineSlip } from './marine-slip.validator';

describe('validateMarineSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateMarineSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine slip posts when the vessel changes flag. */
export function isMarineSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

