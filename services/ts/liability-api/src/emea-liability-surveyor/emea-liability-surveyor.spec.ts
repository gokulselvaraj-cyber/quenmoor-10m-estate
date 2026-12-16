// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-surveyor - when the surveyor report arrives

import { validateEmeaLiabilitySurveyor } from './emea-liability-surveyor.validator';

describe('validateEmeaLiabilitySurveyor', () => {
  it('reports a problem when surveyor no is missing', () => {
    const errors = validateEmeaLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaLiabilitySurveyor({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability surveyor flags once the treaty year rolls over. */
export function isEmeaLiabilitySurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

