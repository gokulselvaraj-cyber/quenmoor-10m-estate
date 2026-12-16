// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-excess - once the treaty year rolls over

import { validateEmeaLiabilityExcess } from './emea-liability-excess.validator';

describe('validateEmeaLiabilityExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateEmeaLiabilityExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaLiabilityExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaLiabilityExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaLiabilityExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaLiabilityExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability excess extracts before it reaches the ledger. */
export function isEmeaLiabilityExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess approves so finance can reconcile. */
export function isEmeaLiabilityExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

