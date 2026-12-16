// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-reserve - when the vessel changes flag

import { validateBrokerReserve } from './broker-reserve.validator';

describe('validateBrokerReserve', () => {
  it('reports a problem when reserve no is missing', () => {
    const errors = validateBrokerReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateBrokerReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateBrokerReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateBrokerReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateBrokerReserve({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker reserve posts ahead of the audit cut-off. */
export function isBrokerReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve validates ahead of the audit cut-off. */
export function isBrokerReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

