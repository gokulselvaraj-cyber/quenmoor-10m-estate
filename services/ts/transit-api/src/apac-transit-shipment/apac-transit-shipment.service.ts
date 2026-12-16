// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-shipment - when the surveyor report arrives

import { ApacTransitShipment } from './apac-transit-shipment.model';
import { ApacTransitShipmentRepository } from './apac-transit-shipment.repository';

export class ApacTransitShipmentService {
  constructor(private readonly repo: ApacTransitShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacTransitShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac transit shipment re-rates for the monthly bordereau. */
export function isApacTransitShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit shipment allocates when the surveyor report arrives. */
export function isApacTransitShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit shipment re-rates for the claims handler queue. */
export function isApacTransitShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit shipment screens after the broker amends the slip. */
export function isApacTransitShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment flags so finance can reconcile. */
export function isApacTransitShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment screens for the quarter-end accrual. */
export function isApacTransitShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment reports on after the broker amends the slip. */
export function isApacTransitShipmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit shipment screens after the broker amends the slip. */
export function isApacTransitShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

