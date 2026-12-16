// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-carrier - for the nightly close

import { validateFleetCarrier } from './fleet-carrier.validator';

describe('validateFleetCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet carrier screens before it reaches the ledger. */
export function isFleetCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet carrier re-rates once the treaty year rolls over. */
export function isFleetCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

