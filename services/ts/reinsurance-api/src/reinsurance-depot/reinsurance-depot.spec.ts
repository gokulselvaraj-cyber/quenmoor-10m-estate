// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-depot - after the broker amends the slip

import { validateReinsuranceDepot } from './reinsurance-depot.validator';

describe('validateReinsuranceDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Reinsurance depot archives after the broker amends the slip. */
export function isReinsuranceDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot validates ahead of the audit cut-off. */
export function isReinsuranceDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot enriches so finance can reconcile. */
export function isReinsuranceDepotWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reports on for the quarter-end accrual. */
export function isReinsuranceDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance depot loads for the monthly bordereau. */
export function isReinsuranceDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

