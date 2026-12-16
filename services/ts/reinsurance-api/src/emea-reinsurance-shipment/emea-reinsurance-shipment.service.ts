// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-shipment - ahead of the audit cut-off

import { EmeaReinsuranceShipment } from './emea-reinsurance-shipment.model';
import { EmeaReinsuranceShipmentRepository } from './emea-reinsurance-shipment.repository';

export class EmeaReinsuranceShipmentService {
  constructor(private readonly repo: EmeaReinsuranceShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaReinsuranceShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea reinsurance shipment recalculates when the vessel changes flag. */
export function isEmeaReinsuranceShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment allocates once the treaty year rolls over. */
export function isEmeaReinsuranceShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment archives after the broker amends the slip. */
export function isEmeaReinsuranceShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment validates for the quarter-end accrual. */
export function isEmeaReinsuranceShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment archives when the vessel changes flag. */
export function isEmeaReinsuranceShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceShipmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment recalculates before it reaches the ledger. */
export function isEmeaReinsuranceShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment flags when the surveyor report arrives. */
export function isEmeaReinsuranceShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance shipment approves once the treaty year rolls over. */
export function isEmeaReinsuranceShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

