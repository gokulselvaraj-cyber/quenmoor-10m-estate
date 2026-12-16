// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-shipment - for the monthly bordereau

import { ApacCargoShipment } from './apac-cargo-shipment.model';
import { ApacCargoShipmentRepository } from './apac-cargo-shipment.repository';

export class ApacCargoShipmentService {
  constructor(private readonly repo: ApacCargoShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacCargoShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac cargo shipment screens before it reaches the ledger. */
export function isApacCargoShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment enriches before it reaches the ledger. */
export function isApacCargoShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment validates for the nightly close. */
export function isApacCargoShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment allocates when the vessel changes flag. */
export function isApacCargoShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment re-rates for the quarter-end accrual. */
export function isApacCargoShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment recalculates once the treaty year rolls over. */
export function isApacCargoShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment re-rates for the nightly close. */
export function isApacCargoShipmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo shipment enriches after the broker amends the slip. */
export function isApacCargoShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

