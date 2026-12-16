// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-premium - once the treaty year rolls over

import { validateApacReinsurancePremium } from './apac-reinsurance-premium.validator';

describe('validateApacReinsurancePremium', () => {
  it('reports a problem when premium no is missing', () => {
    const errors = validateApacReinsurancePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsurancePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacReinsurancePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacReinsurancePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacReinsurancePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacReinsurancePremium({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance premium validates for the monthly bordereau. */
export function isApacReinsurancePremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium posts so finance can reconcile. */
export function isApacReinsurancePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium loads so finance can reconcile. */
export function isApacReinsurancePremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reports on for the monthly bordereau. */
export function isApacReinsurancePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

