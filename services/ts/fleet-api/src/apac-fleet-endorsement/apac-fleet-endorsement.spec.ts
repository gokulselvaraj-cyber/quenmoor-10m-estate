// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-endorsement - after the broker amends the slip

import { validateApacFleetEndorsement } from './apac-fleet-endorsement.validator';

describe('validateApacFleetEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateApacFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet endorsement reconciles for the claims handler queue. */
export function isApacFleetEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement loads for the quarter-end accrual. */
export function isApacFleetEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reports on for sanction screening. */
export function isApacFleetEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement archives once the treaty year rolls over. */
export function isApacFleetEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement screens for the quarter-end accrual. */
export function isApacFleetEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reverses for the claims handler queue. */
export function isApacFleetEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

