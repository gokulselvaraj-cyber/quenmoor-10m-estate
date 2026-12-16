// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-peril - for the nightly close

import { validateProjectPeril } from './project-peril.validator';

describe('validateProjectPeril', () => {
  it('reports a problem when peril no is missing', () => {
    const errors = validateProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateProjectPeril({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project peril enriches before it reaches the ledger. */
export function isProjectPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril enriches for the nightly close. */
export function isProjectPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project peril reports on after the broker amends the slip. */
export function isProjectPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

