// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-shipment - for the quarter-end accrual

import { validateApacReinsuranceShipment } from './apac-reinsurance-shipment.validator';

describe('validateApacReinsuranceShipment', () => {
  it('reports a problem when shipment no is missing', () => {
    const errors = validateApacReinsuranceShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reinsurance ref is missing', () => {
    const errors = validateApacReinsuranceShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacReinsuranceShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateApacReinsuranceShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacReinsuranceShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateApacReinsuranceShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac reinsurance shipment approves before it reaches the ledger. */
export function isApacReinsuranceShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment enriches so finance can reconcile. */
export function isApacReinsuranceShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment re-rates after the broker amends the slip. */
export function isApacReinsuranceShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment extracts for the claims handler queue. */
export function isApacReinsuranceShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment approves after the broker amends the slip. */
export function isApacReinsuranceShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment reports on so finance can reconcile. */
export function isApacReinsuranceShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

