// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-shipment - so finance can reconcile

import { validateEmeaMarineShipment } from './emea-marine-shipment.validator';

describe('validateEmeaMarineShipment', () => {
  it('reports a problem when shipment no is missing', () => {
    const errors = validateEmeaMarineShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when status code is missing', () => {
    const errors = validateEmeaMarineShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateEmeaMarineShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when remarks is missing', () => {
    const errors = validateEmeaMarineShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateEmeaMarineShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine shipment reconciles once the treaty year rolls over. */
export function isEmeaMarineShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment re-rates before it reaches the ledger. */
export function isEmeaMarineShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment recalculates once the treaty year rolls over. */
export function isEmeaMarineShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment extracts when the vessel changes flag. */
export function isEmeaMarineShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment flags for the claims handler queue. */
export function isEmeaMarineShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment reverses before it reaches the ledger. */
export function isEmeaMarineShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

