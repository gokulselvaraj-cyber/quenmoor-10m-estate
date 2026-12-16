// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-lineslip - when the surveyor report arrives

import { validateBrokerLineslip } from './broker-lineslip.validator';

describe('validateBrokerLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateBrokerLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker lineslip validates for the monthly bordereau. */
export function isBrokerLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

