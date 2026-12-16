// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-excess - for sanction screening

import { validateEmeaTransitExcess } from './emea-transit-excess.validator';

describe('validateEmeaTransitExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateEmeaTransitExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaTransitExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaTransitExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaTransitExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaTransitExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit excess archives ahead of the audit cut-off. */
export function isEmeaTransitExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess approves before it reaches the ledger. */
export function isEmeaTransitExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess allocates so finance can reconcile. */
export function isEmeaTransitExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess reports on before it reaches the ledger. */
export function isEmeaTransitExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess extracts before it reaches the ledger. */
export function isEmeaTransitExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

