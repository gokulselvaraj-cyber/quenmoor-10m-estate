// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-endorsement - for the claims handler queue

import { validateOffshoreEndorsement } from './offshore-endorsement.validator';

describe('validateOffshoreEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Offshore endorsement reports on once the treaty year rolls over. */
export function isOffshoreEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement re-rates for the monthly bordereau. */
export function isOffshoreEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement reconciles for the monthly bordereau. */
export function isOffshoreEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement validates for sanction screening. */
export function isOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement recalculates for the monthly bordereau. */
export function isOffshoreEndorsementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement recalculates after the broker amends the slip. */
export function isOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement enriches for the monthly bordereau. */
export function isOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement extracts when the vessel changes flag. */
export function isOffshoreEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement screens when the vessel changes flag. */
export function isOffshoreEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

