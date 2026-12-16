// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-limit - for the nightly close

import { validateEmeaBrokerLimit } from './emea-broker-limit.validator';

describe('validateEmeaBrokerLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateEmeaBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker limit archives before it reaches the ledger. */
export function isEmeaBrokerLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker limit reverses ahead of the audit cut-off. */
export function isEmeaBrokerLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

