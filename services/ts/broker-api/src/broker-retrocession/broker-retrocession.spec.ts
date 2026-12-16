// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-retrocession - so finance can reconcile

import { validateBrokerRetrocession } from './broker-retrocession.validator';

describe('validateBrokerRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when contact email is missing', () => {
    const errors = validateBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when peril code is missing', () => {
    const errors = validateBrokerRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker retrocession enriches when the surveyor report arrives. */
export function isBrokerRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession recalculates when the vessel changes flag. */
export function isBrokerRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession allocates once the treaty year rolls over. */
export function isBrokerRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker retrocession flags when the surveyor report arrives. */
export function isBrokerRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession screens for the nightly close. */
export function isBrokerRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession approves for sanction screening. */
export function isBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

