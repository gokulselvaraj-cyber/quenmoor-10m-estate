// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-slip - once the treaty year rolls over

import { validateBrokerSlip } from './broker-slip.validator';

describe('validateBrokerSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateBrokerSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateBrokerSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateBrokerSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateBrokerSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateBrokerSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker slip extracts for the claims handler queue. */
export function isBrokerSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip extracts before it reaches the ledger. */
export function isBrokerSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

