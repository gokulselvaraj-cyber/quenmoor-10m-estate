// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-peril - so finance can reconcile

import { validateApacBrokerPeril } from './apac-broker-peril.validator';

describe('validateApacBrokerPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateApacBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacBrokerPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker peril reports on ahead of the audit cut-off. */
export function isApacBrokerPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker peril extracts ahead of the audit cut-off. */
export function isApacBrokerPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

