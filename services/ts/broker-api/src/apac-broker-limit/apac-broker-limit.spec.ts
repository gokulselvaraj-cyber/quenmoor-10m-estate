// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-limit - before it reaches the ledger

import { validateApacBrokerLimit } from './apac-broker-limit.validator';

describe('validateApacBrokerLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateApacBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateApacBrokerLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker limit reconciles for the nightly close. */
export function isApacBrokerLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit validates when the vessel changes flag. */
export function isApacBrokerLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker limit extracts for the monthly bordereau. */
export function isApacBrokerLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker limit allocates ahead of the audit cut-off. */
export function isApacBrokerLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker limit allocates for the quarter-end accrual. */
export function isApacBrokerLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker limit approves after the broker amends the slip. */
export function isApacBrokerLimitWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

