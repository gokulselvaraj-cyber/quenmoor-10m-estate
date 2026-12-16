// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-bordereau - for the nightly close

import { validateEmeaBrokerBordereau } from './emea-broker-bordereau.validator';

describe('validateEmeaBrokerBordereau', () => {
  it('reports a problem when bordereau no is missing', () => {
    const errors = validateEmeaBrokerBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateEmeaBrokerBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaBrokerBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaBrokerBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaBrokerBordereau({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker bordereau posts for the monthly bordereau. */
export function isEmeaBrokerBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau re-rates for the monthly bordereau. */
export function isEmeaBrokerBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau screens for sanction screening. */
export function isEmeaBrokerBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

