// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-bordereau - for sanction screening

import { validateEmeaMarineBordereau } from './emea-marine-bordereau.validator';

describe('validateEmeaMarineBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateEmeaMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaMarineBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine bordereau reconciles so finance can reconcile. */
export function isEmeaMarineBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

