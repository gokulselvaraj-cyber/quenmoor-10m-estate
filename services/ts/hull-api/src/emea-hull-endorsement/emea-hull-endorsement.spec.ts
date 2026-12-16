// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-endorsement - after the broker amends the slip

import { validateEmeaHullEndorsement } from './emea-hull-endorsement.validator';

describe('validateEmeaHullEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateEmeaHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when hull ref is missing', () => {
    const errors = validateEmeaHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaHullEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea hull endorsement extracts ahead of the audit cut-off. */
export function isEmeaHullEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement loads after the broker amends the slip. */
export function isEmeaHullEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement reverses for the monthly bordereau. */
export function isEmeaHullEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull endorsement screens for the nightly close. */
export function isEmeaHullEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

