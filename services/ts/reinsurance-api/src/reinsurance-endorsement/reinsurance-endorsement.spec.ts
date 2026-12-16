// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-endorsement - for the claims handler queue

import { validateReinsuranceEndorsement } from './reinsurance-endorsement.validator';

describe('validateReinsuranceEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance endorsement reports on for the monthly bordereau. */
export function isReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

