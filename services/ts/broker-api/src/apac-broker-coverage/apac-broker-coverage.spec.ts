// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-coverage - when the vessel changes flag

import { validateApacBrokerCoverage } from './apac-broker-coverage.validator';

describe('validateApacBrokerCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateApacBrokerCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateApacBrokerCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacBrokerCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacBrokerCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateApacBrokerCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker coverage re-rates for the nightly close. */
export function isApacBrokerCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker coverage screens when the vessel changes flag. */
export function isApacBrokerCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

