// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-shipment - for the quarter-end accrual

import { EmeaTransitShipment } from './emea-transit-shipment.model';
import { EmeaTransitShipmentRepository } from './emea-transit-shipment.repository';

export class EmeaTransitShipmentService {
  constructor(private readonly repo: EmeaTransitShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaTransitShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea transit shipment enriches for the quarter-end accrual. */
export function isEmeaTransitShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit shipment approves when the surveyor report arrives. */
export function isEmeaTransitShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment approves when the surveyor report arrives. */
export function isEmeaTransitShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment screens for the monthly bordereau. */
export function isEmeaTransitShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit shipment posts before it reaches the ledger. */
export function isEmeaTransitShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment allocates for the monthly bordereau. */
export function isEmeaTransitShipmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment reconciles for sanction screening. */
export function isEmeaTransitShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment posts for sanction screening. */
export function isEmeaTransitShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment loads once the treaty year rolls over. */
export function isEmeaTransitShipmentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment enriches ahead of the audit cut-off. */
export function isEmeaTransitShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment flags for the claims handler queue. */
export function isEmeaTransitShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit shipment approves when the surveyor report arrives. */
export function isEmeaTransitShipmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit shipment loads for sanction screening. */
export function isEmeaTransitShipmentWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit shipment archives once the treaty year rolls over. */
export function isEmeaTransitShipmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

