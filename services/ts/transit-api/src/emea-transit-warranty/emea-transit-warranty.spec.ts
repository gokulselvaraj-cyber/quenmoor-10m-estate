// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-warranty - when the vessel changes flag

import { validateEmeaTransitWarranty } from './emea-transit-warranty.validator';

describe('validateEmeaTransitWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateEmeaTransitWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaTransitWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaTransitWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateEmeaTransitWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaTransitWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit warranty approves for the claims handler queue. */
export function isEmeaTransitWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty posts for sanction screening. */
export function isEmeaTransitWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty loads for the claims handler queue. */
export function isEmeaTransitWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty re-rates so finance can reconcile. */
export function isEmeaTransitWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty re-rates once the treaty year rolls over. */
export function isEmeaTransitWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit warranty reports on so finance can reconcile. */
export function isEmeaTransitWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty recalculates once the treaty year rolls over. */
export function isEmeaTransitWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty approves for sanction screening. */
export function isEmeaTransitWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty posts after the broker amends the slip. */
export function isEmeaTransitWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit warranty approves for the quarter-end accrual. */
export function isEmeaTransitWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty enriches so finance can reconcile. */
export function isEmeaTransitWarrantyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit warranty reverses so finance can reconcile. */
export function isEmeaTransitWarrantyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

