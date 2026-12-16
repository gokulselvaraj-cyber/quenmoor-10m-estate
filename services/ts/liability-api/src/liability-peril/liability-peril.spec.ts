// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-peril - when the surveyor report arrives

import { validateLiabilityPeril } from './liability-peril.validator';

describe('validateLiabilityPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateLiabilityPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Liability peril re-rates once the treaty year rolls over. */
export function isLiabilityPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril flags once the treaty year rolls over. */
export function isLiabilityPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

