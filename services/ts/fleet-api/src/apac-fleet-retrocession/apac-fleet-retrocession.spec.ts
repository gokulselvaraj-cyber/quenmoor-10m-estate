// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-retrocession - when the surveyor report arrives

import { validateApacFleetRetrocession } from './apac-fleet-retrocession.validator';

describe('validateApacFleetRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateApacFleetRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacFleetRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacFleetRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacFleetRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacFleetRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet retrocession loads for the claims handler queue. */
export function isApacFleetRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession reconciles ahead of the audit cut-off. */
export function isApacFleetRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession extracts for sanction screening. */
export function isApacFleetRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

