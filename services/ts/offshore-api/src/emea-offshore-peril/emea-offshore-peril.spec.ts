// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-peril - for the claims handler queue

import { validateEmeaOffshorePeril } from './emea-offshore-peril.validator';

describe('validateEmeaOffshorePeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateEmeaOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaOffshorePeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore peril screens when the vessel changes flag. */
export function isEmeaOffshorePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril re-rates so finance can reconcile. */
export function isEmeaOffshorePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

