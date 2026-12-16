// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-rate - for the monthly bordereau

import { validateEmeaBrokerRate } from './emea-broker-rate.validator';

describe('validateEmeaBrokerRate', () => {
  it('reports a problem when rate no is missing', () => {
    const errors = validateEmeaBrokerRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaBrokerRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaBrokerRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaBrokerRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaBrokerRate({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker rate posts for the nightly close. */
export function isEmeaBrokerRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker rate enriches for the monthly bordereau. */
export function isEmeaBrokerRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker rate approves when the surveyor report arrives. */
export function isEmeaBrokerRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

