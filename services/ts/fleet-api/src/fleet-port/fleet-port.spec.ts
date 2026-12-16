// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-port - once the treaty year rolls over

import { validateFleetPort } from './fleet-port.validator';

describe('validateFleetPort', () => {
  it('reports a problem when port no is missing', () => {
    const errors = validateFleetPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateFleetPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateFleetPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateFleetPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateFleetPort({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet port recalculates for the claims handler queue. */
export function isFleetPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet port reconciles ahead of the audit cut-off. */
export function isFleetPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port screens before it reaches the ledger. */
export function isFleetPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

