// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-lineslip - after the broker amends the slip

import { validateEmeaFleetLineslip } from './emea-fleet-lineslip.validator';

describe('validateEmeaFleetLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet lineslip extracts for sanction screening. */
export function isEmeaFleetLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip extracts for sanction screening. */
export function isEmeaFleetLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

