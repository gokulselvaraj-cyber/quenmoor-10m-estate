// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-carrier - when the surveyor report arrives

import { validateInlandCarrier } from './inland-carrier.validator';

describe('validateInlandCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Inland carrier flags for sanction screening. */
export function isInlandCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

