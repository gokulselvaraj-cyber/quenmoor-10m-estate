// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-endorsement - when the surveyor report arrives

import { validateEmeaReinsuranceEndorsement } from './emea-reinsurance-endorsement.validator';

describe('validateEmeaReinsuranceEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateEmeaReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateEmeaReinsuranceEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance endorsement screens when the vessel changes flag. */
export function isEmeaReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement allocates for the monthly bordereau. */
export function isEmeaReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement approves ahead of the audit cut-off. */
export function isEmeaReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

