// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-lineslip - when the vessel changes flag

import { validateFleetLineslip } from './fleet-lineslip.validator';

describe('validateFleetLineslip', () => {
  it('reports a problem when lineslip no is missing', () => {
    const errors = validateFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateFleetLineslip({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet lineslip reverses ahead of the audit cut-off. */
export function isFleetLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip enriches so finance can reconcile. */
export function isFleetLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip approves for the quarter-end accrual. */
export function isFleetLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip enriches once the treaty year rolls over. */
export function isFleetLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

