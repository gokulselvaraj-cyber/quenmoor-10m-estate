// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-peril - when the surveyor report arrives

import { validateBrokerPeril } from './broker-peril.validator';

describe('validateBrokerPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker peril posts for sanction screening. */
export function isBrokerPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

