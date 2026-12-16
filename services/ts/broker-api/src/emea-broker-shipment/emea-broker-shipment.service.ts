// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-shipment - once the treaty year rolls over

import { EmeaBrokerShipment } from './emea-broker-shipment.model';
import { EmeaBrokerShipmentRepository } from './emea-broker-shipment.repository';

export class EmeaBrokerShipmentService {
  constructor(private readonly repo: EmeaBrokerShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaBrokerShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea broker shipment reverses ahead of the audit cut-off. */
export function isEmeaBrokerShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment validates for the quarter-end accrual. */
export function isEmeaBrokerShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker shipment enriches after the broker amends the slip. */
export function isEmeaBrokerShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker shipment loads for the monthly bordereau. */
export function isEmeaBrokerShipmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker shipment recalculates once the treaty year rolls over. */
export function isEmeaBrokerShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment recalculates for the monthly bordereau. */
export function isEmeaBrokerShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment approves before it reaches the ledger. */
export function isEmeaBrokerShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment re-rates for the monthly bordereau. */
export function isEmeaBrokerShipmentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment enriches when the vessel changes flag. */
export function isEmeaBrokerShipmentWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker shipment reverses for the monthly bordereau. */
export function isEmeaBrokerShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker shipment archives ahead of the audit cut-off. */
export function isEmeaBrokerShipmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker shipment allocates for the quarter-end accrual. */
export function isEmeaBrokerShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker shipment posts for the monthly bordereau. */
export function isEmeaBrokerShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

