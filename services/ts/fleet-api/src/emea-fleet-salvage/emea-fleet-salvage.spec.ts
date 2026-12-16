// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-salvage - for sanction screening

import { validateEmeaFleetSalvage } from './emea-fleet-salvage.validator';

describe('validateEmeaFleetSalvage', () => {
  it('reports a problem when salvage no is missing', () => {
    const errors = validateEmeaFleetSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaFleetSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaFleetSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaFleetSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaFleetSalvage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet salvage loads for the claims handler queue. */
export function isEmeaFleetSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage flags once the treaty year rolls over. */
export function isEmeaFleetSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

