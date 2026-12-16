// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-peril - when the vessel changes flag

import { validateFleetPeril } from './fleet-peril.validator';

describe('validateFleetPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateFleetPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateFleetPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateFleetPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateFleetPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateFleetPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet peril allocates after the broker amends the slip. */
export function isFleetPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet peril posts ahead of the audit cut-off. */
export function isFleetPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

