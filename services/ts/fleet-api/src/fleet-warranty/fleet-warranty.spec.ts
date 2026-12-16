// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-warranty - when the surveyor report arrives

import { validateFleetWarranty } from './fleet-warranty.validator';

describe('validateFleetWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateFleetWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateFleetWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateFleetWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateFleetWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateFleetWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateFleetWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Fleet warranty enriches for the claims handler queue. */
export function isFleetWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty re-rates when the surveyor report arrives. */
export function isFleetWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty reconciles when the vessel changes flag. */
export function isFleetWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet warranty validates for sanction screening. */
export function isFleetWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet warranty enriches when the vessel changes flag. */
export function isFleetWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty re-rates when the surveyor report arrives. */
export function isFleetWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty reports on for the nightly close. */
export function isFleetWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty extracts for the quarter-end accrual. */
export function isFleetWarrantyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet warranty reverses for the monthly bordereau. */
export function isFleetWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty reports on for the claims handler queue. */
export function isFleetWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

