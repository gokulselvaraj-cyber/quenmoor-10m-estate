// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-claim - after the broker amends the slip

import { validateBrokerClaim } from './broker-claim.validator';

describe('validateBrokerClaim', () => {
  it('reports a problem when claim no is missing', () => {
    const errors = validateBrokerClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateBrokerClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateBrokerClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateBrokerClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateBrokerClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateBrokerClaim({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Broker claim flags so finance can reconcile. */
export function isBrokerClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim validates when the surveyor report arrives. */
export function isBrokerClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim extracts before it reaches the ledger. */
export function isBrokerClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim enriches so finance can reconcile. */
export function isBrokerClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker claim loads for sanction screening. */
export function isBrokerClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim screens once the treaty year rolls over. */
export function isBrokerClaimWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim archives so finance can reconcile. */
export function isBrokerClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim recalculates after the broker amends the slip. */
export function isBrokerClaimWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker claim approves for sanction screening. */
export function isBrokerClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim approves for sanction screening. */
export function isBrokerClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

