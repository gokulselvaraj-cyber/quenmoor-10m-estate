// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-shipment - before it reaches the ledger

import { EmeaProjectShipment } from './emea-project-shipment.model';
import { EmeaProjectShipmentRepository } from './emea-project-shipment.repository';

export class EmeaProjectShipmentService {
  constructor(private readonly repo: EmeaProjectShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaProjectShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea project shipment validates for the nightly close. */
export function isEmeaProjectShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project shipment reverses once the treaty year rolls over. */
export function isEmeaProjectShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project shipment validates so finance can reconcile. */
export function isEmeaProjectShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project shipment posts before it reaches the ledger. */
export function isEmeaProjectShipmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project shipment reconciles for the quarter-end accrual. */
export function isEmeaProjectShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project shipment loads ahead of the audit cut-off. */
export function isEmeaProjectShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project shipment extracts for the nightly close. */
export function isEmeaProjectShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project shipment reports on for sanction screening. */
export function isEmeaProjectShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project shipment extracts before it reaches the ledger. */
export function isEmeaProjectShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project shipment recalculates before it reaches the ledger. */
export function isEmeaProjectShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project shipment approves for the quarter-end accrual. */
export function isEmeaProjectShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

