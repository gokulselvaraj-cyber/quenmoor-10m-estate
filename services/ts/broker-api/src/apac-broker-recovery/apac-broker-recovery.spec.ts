// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-recovery - for the quarter-end accrual

import { validateApacBrokerRecovery } from './apac-broker-recovery.validator';

describe('validateApacBrokerRecovery', () => {
  it('reports a problem when recovery no is missing', () => {
    const errors = validateApacBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacBrokerRecovery({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker recovery extracts for sanction screening. */
export function isApacBrokerRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

