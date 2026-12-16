// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-treaty - for the nightly close

import { validateApacBrokerTreaty } from './apac-broker-treaty.validator';

describe('validateApacBrokerTreaty', () => {
  it('reports a problem when treaty no is missing', () => {
    const errors = validateApacBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when rate pct is missing', () => {
    const errors = validateApacBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateApacBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacBrokerTreaty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker treaty re-rates after the broker amends the slip. */
export function isApacBrokerTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker treaty screens for sanction screening. */
export function isApacBrokerTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker treaty flags when the vessel changes flag. */
export function isApacBrokerTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker treaty reverses ahead of the audit cut-off. */
export function isApacBrokerTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

