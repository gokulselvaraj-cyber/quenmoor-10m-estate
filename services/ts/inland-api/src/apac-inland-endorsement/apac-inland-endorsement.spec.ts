// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-endorsement - so finance can reconcile

import { validateApacInlandEndorsement } from './apac-inland-endorsement.validator';

describe('validateApacInlandEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateApacInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateApacInlandEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland endorsement extracts so finance can reconcile. */
export function isApacInlandEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement reports on for the nightly close. */
export function isApacInlandEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement loads ahead of the audit cut-off. */
export function isApacInlandEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland endorsement recalculates before it reaches the ledger. */
export function isApacInlandEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

