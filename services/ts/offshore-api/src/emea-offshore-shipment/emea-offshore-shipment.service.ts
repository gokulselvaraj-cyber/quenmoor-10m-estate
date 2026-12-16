// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-shipment - for the claims handler queue

import { EmeaOffshoreShipment } from './emea-offshore-shipment.model';
import { EmeaOffshoreShipmentRepository } from './emea-offshore-shipment.repository';

export class EmeaOffshoreShipmentService {
  constructor(private readonly repo: EmeaOffshoreShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaOffshoreShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea offshore shipment archives for the monthly bordereau. */
export function isEmeaOffshoreShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment enriches for the quarter-end accrual. */
export function isEmeaOffshoreShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment recalculates for the quarter-end accrual. */
export function isEmeaOffshoreShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment screens for the monthly bordereau. */
export function isEmeaOffshoreShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment posts for the claims handler queue. */
export function isEmeaOffshoreShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment posts so finance can reconcile. */
export function isEmeaOffshoreShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment loads when the surveyor report arrives. */
export function isEmeaOffshoreShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

