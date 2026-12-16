// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-depot - when the surveyor report arrives

import { validateEmeaReinsuranceDepot } from './emea-reinsurance-depot.validator';

describe('validateEmeaReinsuranceDepot', () => {
  it('reports a problem when depot no is missing', () => {
    const errors = validateEmeaReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateEmeaReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaReinsuranceDepot({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea reinsurance depot allocates for the claims handler queue. */
export function isEmeaReinsuranceDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot recalculates before it reaches the ledger. */
export function isEmeaReinsuranceDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot recalculates when the vessel changes flag. */
export function isEmeaReinsuranceDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot loads ahead of the audit cut-off. */
export function isEmeaReinsuranceDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot validates after the broker amends the slip. */
export function isEmeaReinsuranceDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot validates ahead of the audit cut-off. */
export function isEmeaReinsuranceDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot flags for the monthly bordereau. */
export function isEmeaReinsuranceDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

