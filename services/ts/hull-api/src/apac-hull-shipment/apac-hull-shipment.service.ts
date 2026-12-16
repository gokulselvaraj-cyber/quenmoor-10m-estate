// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-shipment - for the claims handler queue

import { ApacHullShipment } from './apac-hull-shipment.model';
import { ApacHullShipmentRepository } from './apac-hull-shipment.repository';

export class ApacHullShipmentService {
  constructor(private readonly repo: ApacHullShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacHullShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac hull shipment re-rates after the broker amends the slip. */
export function isApacHullShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment allocates when the vessel changes flag. */
export function isApacHullShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment allocates for the quarter-end accrual. */
export function isApacHullShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reconciles for the monthly bordereau. */
export function isApacHullShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reverses for the nightly close. */
export function isApacHullShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment re-rates so finance can reconcile. */
export function isApacHullShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment extracts after the broker amends the slip. */
export function isApacHullShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull shipment flags for the nightly close. */
export function isApacHullShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

