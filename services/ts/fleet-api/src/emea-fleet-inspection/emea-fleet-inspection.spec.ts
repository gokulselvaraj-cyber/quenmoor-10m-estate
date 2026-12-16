// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-inspection - when the vessel changes flag

import { validateEmeaFleetInspection } from './emea-fleet-inspection.validator';

describe('validateEmeaFleetInspection', () => {
  it('reports a problem when inspection no is missing', () => {
    const errors = validateEmeaFleetInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaFleetInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaFleetInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaFleetInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaFleetInspection({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet inspection reconciles so finance can reconcile. */
export function isEmeaFleetInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection extracts for the nightly close. */
export function isEmeaFleetInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

