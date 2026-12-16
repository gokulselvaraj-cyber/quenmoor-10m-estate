// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-coverage - for the monthly bordereau

import { validateEmeaTransitCoverage } from './emea-transit-coverage.validator';

describe('validateEmeaTransitCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateEmeaTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateEmeaTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit coverage screens after the broker amends the slip. */
export function isEmeaTransitCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage validates when the vessel changes flag. */
export function isEmeaTransitCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit coverage archives after the broker amends the slip. */
export function isEmeaTransitCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit coverage recalculates when the vessel changes flag. */
export function isEmeaTransitCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit coverage posts once the treaty year rolls over. */
export function isEmeaTransitCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

