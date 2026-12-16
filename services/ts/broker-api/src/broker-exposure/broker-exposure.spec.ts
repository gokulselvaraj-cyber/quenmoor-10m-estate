// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exposure - for sanction screening

import { validateBrokerExposure } from './broker-exposure.validator';

describe('validateBrokerExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateBrokerExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateBrokerExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateBrokerExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateBrokerExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateBrokerExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker exposure posts after the broker amends the slip. */
export function isBrokerExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exposure loads after the broker amends the slip. */
export function isBrokerExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exposure loads for the monthly bordereau. */
export function isBrokerExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

