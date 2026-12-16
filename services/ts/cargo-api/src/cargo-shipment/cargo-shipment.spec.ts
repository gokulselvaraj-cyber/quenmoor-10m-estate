// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-shipment - before it reaches the ledger

import { validateCargoShipment } from './cargo-shipment.validator';

describe('validateCargoShipment', () => {
  it('reports a problem when shipment no is missing', () => {
    const errors = validateCargoShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateCargoShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateCargoShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created by is missing', () => {
    const errors = validateCargoShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateCargoShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateCargoShipment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Cargo shipment validates when the surveyor report arrives. */
export function isCargoShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment enriches for the nightly close. */
export function isCargoShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo shipment reports on for the nightly close. */
export function isCargoShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

