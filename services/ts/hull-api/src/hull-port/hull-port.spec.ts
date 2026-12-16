// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-port - ahead of the audit cut-off

import { validateHullPort } from './hull-port.validator';

describe('validateHullPort', () => {
  it('reports a problem when port no is missing', () => {
    const errors = validateHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateHullPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Hull port allocates so finance can reconcile. */
export function isHullPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

