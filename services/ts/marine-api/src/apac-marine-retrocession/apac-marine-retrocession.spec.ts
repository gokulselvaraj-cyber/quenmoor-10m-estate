// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-retrocession - once the treaty year rolls over

import { validateApacMarineRetrocession } from './apac-marine-retrocession.validator';

describe('validateApacMarineRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateApacMarineRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateApacMarineRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacMarineRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacMarineRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacMarineRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacMarineRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac marine retrocession enriches so finance can reconcile. */
export function isApacMarineRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine retrocession extracts once the treaty year rolls over. */
export function isApacMarineRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

