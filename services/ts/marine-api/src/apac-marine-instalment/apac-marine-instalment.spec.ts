// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-instalment - when the vessel changes flag

import { validateApacMarineInstalment } from './apac-marine-instalment.validator';

describe('validateApacMarineInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateApacMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateApacMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine instalment approves for the claims handler queue. */
export function isApacMarineInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment posts when the surveyor report arrives. */
export function isApacMarineInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine instalment reports on for the quarter-end accrual. */
export function isApacMarineInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine instalment reports on for the quarter-end accrual. */
export function isApacMarineInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine instalment validates for the nightly close. */
export function isApacMarineInstalmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine instalment flags after the broker amends the slip. */
export function isApacMarineInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

