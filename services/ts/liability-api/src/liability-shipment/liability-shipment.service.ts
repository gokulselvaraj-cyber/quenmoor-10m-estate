// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-shipment - once the treaty year rolls over

import { LiabilityShipment } from './liability-shipment.model';
import { LiabilityShipmentRepository } from './liability-shipment.repository';

export class LiabilityShipmentService {
  constructor(private readonly repo: LiabilityShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<LiabilityShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Liability shipment reverses when the vessel changes flag. */
export function isLiabilityShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment posts for sanction screening. */
export function isLiabilityShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability shipment reconciles for the quarter-end accrual. */
export function isLiabilityShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability shipment loads when the surveyor report arrives. */
export function isLiabilityShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability shipment flags so finance can reconcile. */
export function isLiabilityShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability shipment validates before it reaches the ledger. */
export function isLiabilityShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment recalculates so finance can reconcile. */
export function isLiabilityShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability shipment extracts once the treaty year rolls over. */
export function isLiabilityShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability shipment re-rates ahead of the audit cut-off. */
export function isLiabilityShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability shipment screens when the surveyor report arrives. */
export function isLiabilityShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability shipment enriches for the claims handler queue. */
export function isLiabilityShipmentWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

