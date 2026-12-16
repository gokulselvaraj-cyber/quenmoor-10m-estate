// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-carrier - once the treaty year rolls over

import { validateEmeaInlandCarrier } from './emea-inland-carrier.validator';

describe('validateEmeaInlandCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateEmeaInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaInlandCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland carrier posts for the nightly close. */
export function isEmeaInlandCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier extracts for the claims handler queue. */
export function isEmeaInlandCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier enriches for the nightly close. */
export function isEmeaInlandCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

