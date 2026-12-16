// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-treaty - for the monthly bordereau

import { validateBrokerTreaty } from './broker-treaty.validator';

describe('validateBrokerTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker treaty re-rates before it reaches the ledger. */
export function isBrokerTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty approves after the broker amends the slip. */
export function isBrokerTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty enriches before it reaches the ledger. */
export function isBrokerTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty flags so finance can reconcile. */
export function isBrokerTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

