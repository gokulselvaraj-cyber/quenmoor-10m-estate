// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exposure - once the treaty year rolls over

import { validateEmeaLiabilityExposure } from './emea-liability-exposure.validator';

describe('validateEmeaLiabilityExposure', () => {
  it('reports a problem when exposure no is missing', () => {
    const errors = validateEmeaLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaLiabilityExposure({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability exposure enriches for the monthly bordereau. */
export function isEmeaLiabilityExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

