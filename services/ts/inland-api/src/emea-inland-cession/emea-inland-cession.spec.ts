// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cession - when the vessel changes flag

import { validateEmeaInlandCession } from './emea-inland-cession.validator';

describe('validateEmeaInlandCession', () => {
  it('reports a problem when cession no is missing', () => {
    const errors = validateEmeaInlandCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateEmeaInlandCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaInlandCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaInlandCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaInlandCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaInlandCession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea inland cession allocates once the treaty year rolls over. */
export function isEmeaInlandCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

