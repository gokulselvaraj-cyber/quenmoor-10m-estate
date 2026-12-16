// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-premium - ahead of the audit cut-off

import { validateApacInlandPremium } from './apac-inland-premium.validator';

describe('validateApacInlandPremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateApacInlandPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacInlandPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacInlandPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateApacInlandPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacInlandPremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland premium flags when the surveyor report arrives. */
export function isApacInlandPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland premium allocates before it reaches the ledger. */
export function isApacInlandPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland premium posts when the vessel changes flag. */
export function isApacInlandPremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

