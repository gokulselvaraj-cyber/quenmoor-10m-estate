// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-slip - before it reaches the ledger

import { validateEmeaProjectSlip } from './emea-project-slip.validator';

describe('validateEmeaProjectSlip', () => {
  it('reports a problem when slip no is missing', () => {
    const errors = validateEmeaProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateEmeaProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaProjectSlip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea project slip screens when the surveyor report arrives. */
export function isEmeaProjectSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project slip reports on once the treaty year rolls over. */
export function isEmeaProjectSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project slip loads when the surveyor report arrives. */
export function isEmeaProjectSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project slip screens for the claims handler queue. */
export function isEmeaProjectSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

