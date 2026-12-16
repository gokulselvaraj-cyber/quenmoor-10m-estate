// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-shipment - for the monthly bordereau

import { ApacProjectShipment } from './apac-project-shipment.model';
import { ApacProjectShipmentRepository } from './apac-project-shipment.repository';

export class ApacProjectShipmentService {
  constructor(private readonly repo: ApacProjectShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacProjectShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac project shipment re-rates when the surveyor report arrives. */
export function isApacProjectShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project shipment reverses once the treaty year rolls over. */
export function isApacProjectShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project shipment flags for the claims handler queue. */
export function isApacProjectShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project shipment allocates for the monthly bordereau. */
export function isApacProjectShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project shipment enriches when the vessel changes flag. */
export function isApacProjectShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project shipment recalculates when the surveyor report arrives. */
export function isApacProjectShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project shipment allocates ahead of the audit cut-off. */
export function isApacProjectShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

