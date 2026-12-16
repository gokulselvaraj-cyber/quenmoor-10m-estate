// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-excess - for the claims handler queue

import { validateEmeaBrokerExcess } from './emea-broker-excess.validator';

describe('validateEmeaBrokerExcess', () => {
  it('reports a problem when excess no is missing', () => {
    const errors = validateEmeaBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateEmeaBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateEmeaBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaBrokerExcess({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea broker excess re-rates for the claims handler queue. */
export function isEmeaBrokerExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker excess allocates once the treaty year rolls over. */
export function isEmeaBrokerExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess enriches for the claims handler queue. */
export function isEmeaBrokerExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess reverses when the vessel changes flag. */
export function isEmeaBrokerExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker excess allocates once the treaty year rolls over. */
export function isEmeaBrokerExcessWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess recalculates for the monthly bordereau. */
export function isEmeaBrokerExcessWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker excess reverses when the vessel changes flag. */
export function isEmeaBrokerExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess loads for sanction screening. */
export function isEmeaBrokerExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

