// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-warranty - for the nightly close

import { validateApacBrokerWarranty } from './apac-broker-warranty.validator';

describe('validateApacBrokerWarranty', () => {
  it('reports a problem when warranty no is missing', () => {
    const errors = validateApacBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateApacBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateApacBrokerWarranty({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac broker warranty reports on for sanction screening. */
export function isApacBrokerWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty screens for the nightly close. */
export function isApacBrokerWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty re-rates for the monthly bordereau. */
export function isApacBrokerWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty validates when the vessel changes flag. */
export function isApacBrokerWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty extracts for the quarter-end accrual. */
export function isApacBrokerWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty approves once the treaty year rolls over. */
export function isApacBrokerWarrantyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty validates ahead of the audit cut-off. */
export function isApacBrokerWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty posts after the broker amends the slip. */
export function isApacBrokerWarrantyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty re-rates for the monthly bordereau. */
export function isApacBrokerWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

