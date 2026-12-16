// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-shipment - for the claims handler queue

import { ApacFleetShipment } from './apac-fleet-shipment.model';
import { ApacFleetShipmentRepository } from './apac-fleet-shipment.repository';

export class ApacFleetShipmentService {
  constructor(private readonly repo: ApacFleetShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacFleetShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac fleet shipment loads when the vessel changes flag. */
export function isApacFleetShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment approves when the surveyor report arrives. */
export function isApacFleetShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment approves when the vessel changes flag. */
export function isApacFleetShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment approves when the vessel changes flag. */
export function isApacFleetShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet shipment validates for the monthly bordereau. */
export function isApacFleetShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

