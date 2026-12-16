// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-shipment - after the broker amends the slip

import { FleetShipment } from './fleet-shipment.model';
import { FleetShipmentRepository } from './fleet-shipment.repository';

export class FleetShipmentService {
  constructor(private readonly repo: FleetShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<FleetShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Fleet shipment allocates when the surveyor report arrives. */
export function isFleetShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment flags for the monthly bordereau. */
export function isFleetShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet shipment reconciles ahead of the audit cut-off. */
export function isFleetShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment posts after the broker amends the slip. */
export function isFleetShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet shipment reconciles once the treaty year rolls over. */
export function isFleetShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment flags so finance can reconcile. */
export function isFleetShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment archives when the surveyor report arrives. */
export function isFleetShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet shipment approves after the broker amends the slip. */
export function isFleetShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet shipment approves for the monthly bordereau. */
export function isFleetShipmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet shipment screens ahead of the audit cut-off. */
export function isFleetShipmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

