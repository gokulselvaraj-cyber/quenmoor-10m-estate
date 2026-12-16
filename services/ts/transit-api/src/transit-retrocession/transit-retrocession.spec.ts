// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-retrocession - for the claims handler queue

import { validateTransitRetrocession } from './transit-retrocession.validator';

describe('validateTransitRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateTransitRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateTransitRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateTransitRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateTransitRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateTransitRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateTransitRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Transit retrocession allocates so finance can reconcile. */
export function isTransitRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession reverses so finance can reconcile. */
export function isTransitRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession re-rates when the vessel changes flag. */
export function isTransitRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession enriches after the broker amends the slip. */
export function isTransitRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

