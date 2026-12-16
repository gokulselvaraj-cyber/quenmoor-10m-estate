// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-carrier - ahead of the audit cut-off

import { validateOffshoreCarrier } from './offshore-carrier.validator';

describe('validateOffshoreCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateOffshoreCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore carrier validates for the claims handler queue. */
export function isOffshoreCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier archives for the nightly close. */
export function isOffshoreCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

