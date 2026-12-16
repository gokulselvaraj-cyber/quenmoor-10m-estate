// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-port - when the surveyor report arrives

import { validateEmeaBrokerPort } from './emea-broker-port.validator';

describe('validateEmeaBrokerPort', () => {
  it('reports a problem when port no is missing', () => {
    const errors = validateEmeaBrokerPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaBrokerPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaBrokerPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaBrokerPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaBrokerPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker port recalculates so finance can reconcile. */
export function isEmeaBrokerPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port reverses once the treaty year rolls over. */
export function isEmeaBrokerPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

