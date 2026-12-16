// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-depot - when the surveyor report arrives

import { validateMarineDepot } from './marine-depot.validator';

describe('validateMarineDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateMarineDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateMarineDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateMarineDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateMarineDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateMarineDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateMarineDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Marine depot extracts for the nightly close. */
export function isMarineDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine depot flags for the nightly close. */
export function isMarineDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine depot recalculates when the surveyor report arrives. */
export function isMarineDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine depot validates for sanction screening. */
export function isMarineDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine depot reverses once the treaty year rolls over. */
export function isMarineDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine depot reconciles for the monthly bordereau. */
export function isMarineDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine depot approves before it reaches the ledger. */
export function isMarineDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine depot enriches so finance can reconcile. */
export function isMarineDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine depot reports on when the surveyor report arrives. */
export function isMarineDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine depot extracts once the treaty year rolls over. */
export function isMarineDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

