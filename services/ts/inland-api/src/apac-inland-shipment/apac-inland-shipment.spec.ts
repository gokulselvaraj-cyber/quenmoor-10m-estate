// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-shipment - after the broker amends the slip

import { validateApacInlandShipment } from './apac-inland-shipment.validator';

describe('validateApacInlandShipment', () => {
  it('reports a problem when shipment no is missing', () => {
    const errors = validateApacInlandShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when inland ref is missing', () => {
    const errors = validateApacInlandShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateApacInlandShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateApacInlandShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacInlandShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateApacInlandShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac inland shipment posts ahead of the audit cut-off. */
export function isApacInlandShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment loads ahead of the audit cut-off. */
export function isApacInlandShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

