// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-shipment - for sanction screening

import { ApacMarineShipment } from './apac-marine-shipment.model';
import { ApacMarineShipmentRepository } from './apac-marine-shipment.repository';

export class ApacMarineShipmentService {
  constructor(private readonly repo: ApacMarineShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacMarineShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac marine shipment approves so finance can reconcile. */
export function isApacMarineShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine shipment loads after the broker amends the slip. */
export function isApacMarineShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reconciles for the claims handler queue. */
export function isApacMarineShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine shipment posts so finance can reconcile. */
export function isApacMarineShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment loads when the surveyor report arrives. */
export function isApacMarineShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment archives so finance can reconcile. */
export function isApacMarineShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reconciles for the claims handler queue. */
export function isApacMarineShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine shipment recalculates for the nightly close. */
export function isApacMarineShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment loads once the treaty year rolls over. */
export function isApacMarineShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine shipment reconciles for the monthly bordereau. */
export function isApacMarineShipmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

