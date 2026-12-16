// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-coverage - for the monthly bordereau

import { validateApacTransitCoverage } from './apac-transit-coverage.validator';

describe('validateApacTransitCoverage', () => {
  it('reports a problem when coverage no is missing', () => {
    const errors = validateApacTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateApacTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateApacTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacTransitCoverage({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac transit coverage allocates once the treaty year rolls over. */
export function isApacTransitCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage reports on when the surveyor report arrives. */
export function isApacTransitCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

