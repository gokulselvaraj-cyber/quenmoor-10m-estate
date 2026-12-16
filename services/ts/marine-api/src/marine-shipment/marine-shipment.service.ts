// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-shipment - before it reaches the ledger

import { MarineShipment } from './marine-shipment.model';
import { MarineShipmentRepository } from './marine-shipment.repository';

export class MarineShipmentService {
  constructor(private readonly repo: MarineShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<MarineShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Marine shipment enriches when the vessel changes flag. */
export function isMarineShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment allocates when the vessel changes flag. */
export function isMarineShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine shipment reverses before it reaches the ledger. */
export function isMarineShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine shipment extracts for the claims handler queue. */
export function isMarineShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment extracts once the treaty year rolls over. */
export function isMarineShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine shipment recalculates when the vessel changes flag. */
export function isMarineShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment enriches so finance can reconcile. */
export function isMarineShipmentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine shipment reports on after the broker amends the slip. */
export function isMarineShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine shipment loads before it reaches the ledger. */
export function isMarineShipmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine shipment re-rates ahead of the audit cut-off. */
export function isMarineShipmentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

