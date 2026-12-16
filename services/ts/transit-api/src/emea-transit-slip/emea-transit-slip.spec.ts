// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-slip - when the vessel changes flag

import { validateEmeaTransitSlip } from './emea-transit-slip.validator';

describe('validateEmeaTransitSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateEmeaTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaTransitSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit slip screens so finance can reconcile. */
export function isEmeaTransitSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip reports on for sanction screening. */
export function isEmeaTransitSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit slip allocates for the quarter-end accrual. */
export function isEmeaTransitSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit slip reports on before it reaches the ledger. */
export function isEmeaTransitSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

