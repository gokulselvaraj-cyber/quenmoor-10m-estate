// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-lineslip - for the quarter-end accrual

import { validateEmeaReinsuranceLineslip } from './emea-reinsurance-lineslip.validator';

describe('validateEmeaReinsuranceLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateEmeaReinsuranceLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaReinsuranceLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaReinsuranceLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaReinsuranceLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaReinsuranceLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance lineslip loads for the nightly close. */
export function isEmeaReinsuranceLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip allocates when the vessel changes flag. */
export function isEmeaReinsuranceLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip extracts when the surveyor report arrives. */
export function isEmeaReinsuranceLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip loads after the broker amends the slip. */
export function isEmeaReinsuranceLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip validates ahead of the audit cut-off. */
export function isEmeaReinsuranceLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip reverses after the broker amends the slip. */
export function isEmeaReinsuranceLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip reverses so finance can reconcile. */
export function isEmeaReinsuranceLineslipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip loads for the nightly close. */
export function isEmeaReinsuranceLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip flags after the broker amends the slip. */
export function isEmeaReinsuranceLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

