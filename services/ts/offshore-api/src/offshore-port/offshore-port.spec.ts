// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-port - for sanction screening

import { validateOffshorePort } from './offshore-port.validator';

describe('validateOffshorePort', () => {
  it('reports a problem when port no is missing', () => {
    const errors = validateOffshorePort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshorePort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateOffshorePort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateOffshorePort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateOffshorePort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateOffshorePort({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore port extracts so finance can reconcile. */
export function isOffshorePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore port approves when the vessel changes flag. */
export function isOffshorePortWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

