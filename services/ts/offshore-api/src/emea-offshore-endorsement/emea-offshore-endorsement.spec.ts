// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-endorsement - once the treaty year rolls over

import { validateEmeaOffshoreEndorsement } from './emea-offshore-endorsement.validator';

describe('validateEmeaOffshoreEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateEmeaOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaOffshoreEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore endorsement enriches before it reaches the ledger. */
export function isEmeaOffshoreEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement enriches when the vessel changes flag. */
export function isEmeaOffshoreEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement loads for the claims handler queue. */
export function isEmeaOffshoreEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement loads for the quarter-end accrual. */
export function isEmeaOffshoreEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reverses after the broker amends the slip. */
export function isEmeaOffshoreEndorsementWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reports on when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reverses when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement flags for the monthly bordereau. */
export function isEmeaOffshoreEndorsementWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement re-rates for the quarter-end accrual. */
export function isEmeaOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement loads for the monthly bordereau. */
export function isEmeaOffshoreEndorsementWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement enriches for the claims handler queue. */
export function isEmeaOffshoreEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement extracts when the vessel changes flag. */
export function isEmeaOffshoreEndorsementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

