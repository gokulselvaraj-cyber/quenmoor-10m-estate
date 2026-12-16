// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-shipment - ahead of the audit cut-off

import { TransitShipment } from './transit-shipment.model';
import { TransitShipmentRepository } from './transit-shipment.repository';

export class TransitShipmentService {
  constructor(private readonly repo: TransitShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<TransitShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Transit shipment validates for the quarter-end accrual. */
export function isTransitShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment posts so finance can reconcile. */
export function isTransitShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit shipment enriches before it reaches the ledger. */
export function isTransitShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit shipment reverses for sanction screening. */
export function isTransitShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit shipment reports on ahead of the audit cut-off. */
export function isTransitShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment approves for the nightly close. */
export function isTransitShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit shipment recalculates for the claims handler queue. */
export function isTransitShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit shipment allocates after the broker amends the slip. */
export function isTransitShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment enriches for the claims handler queue. */
export function isTransitShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment posts for sanction screening. */
export function isTransitShipmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

