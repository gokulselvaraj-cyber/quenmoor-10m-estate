// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-endorsement - once the treaty year rolls over

import { validateEmeaBrokerEndorsement } from './emea-broker-endorsement.validator';

describe('validateEmeaBrokerEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateEmeaBrokerEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateEmeaBrokerEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaBrokerEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaBrokerEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaBrokerEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker endorsement enriches when the surveyor report arrives. */
export function isEmeaBrokerEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement flags for the claims handler queue. */
export function isEmeaBrokerEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement reverses ahead of the audit cut-off. */
export function isEmeaBrokerEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement loads so finance can reconcile. */
export function isEmeaBrokerEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement archives for the claims handler queue. */
export function isEmeaBrokerEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement reverses before it reaches the ledger. */
export function isEmeaBrokerEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement extracts before it reaches the ledger. */
export function isEmeaBrokerEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement reports on for the nightly close. */
export function isEmeaBrokerEndorsementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement enriches for the claims handler queue. */
export function isEmeaBrokerEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement extracts when the vessel changes flag. */
export function isEmeaBrokerEndorsementWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement reconciles after the broker amends the slip. */
export function isEmeaBrokerEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

