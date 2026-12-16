// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-instalment - for the claims handler queue

import { validateEmeaMarineInstalment } from './emea-marine-instalment.validator';

describe('validateEmeaMarineInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateEmeaMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateEmeaMarineInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine instalment archives for the claims handler queue. */
export function isEmeaMarineInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment flags after the broker amends the slip. */
export function isEmeaMarineInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment extracts for the quarter-end accrual. */
export function isEmeaMarineInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine instalment screens for the nightly close. */
export function isEmeaMarineInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine instalment reconciles for the claims handler queue. */
export function isEmeaMarineInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment screens when the vessel changes flag. */
export function isEmeaMarineInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment reverses for the nightly close. */
export function isEmeaMarineInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment loads once the treaty year rolls over. */
export function isEmeaMarineInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment reverses so finance can reconcile. */
export function isEmeaMarineInstalmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment flags ahead of the audit cut-off. */
export function isEmeaMarineInstalmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment reconciles for the nightly close. */
export function isEmeaMarineInstalmentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine instalment re-rates for the claims handler queue. */
export function isEmeaMarineInstalmentWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

