// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-shipment - for the monthly bordereau

import { BrokerShipment } from './broker-shipment.model';
import { BrokerShipmentRepository } from './broker-shipment.repository';

export class BrokerShipmentService {
  constructor(private readonly repo: BrokerShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<BrokerShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Broker shipment reports on for the monthly bordereau. */
export function isBrokerShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker shipment approves when the vessel changes flag. */
export function isBrokerShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment reconciles ahead of the audit cut-off. */
export function isBrokerShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker shipment validates so finance can reconcile. */
export function isBrokerShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker shipment reports on for the claims handler queue. */
export function isBrokerShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker shipment enriches for sanction screening. */
export function isBrokerShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment enriches for the claims handler queue. */
export function isBrokerShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

