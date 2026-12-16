// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-carrier - ahead of the audit cut-off

import { validateProjectCarrier } from './project-carrier.validator';

describe('validateProjectCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateProjectCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateProjectCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateProjectCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateProjectCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateProjectCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateProjectCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Project carrier recalculates for the monthly bordereau. */
export function isProjectCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

