// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-shipment - after the broker amends the slip

import { EmeaHullShipment } from './emea-hull-shipment.model';
import { EmeaHullShipmentRepository } from './emea-hull-shipment.repository';

export class EmeaHullShipmentService {
  constructor(private readonly repo: EmeaHullShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaHullShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea hull shipment reports on for the claims handler queue. */
export function isEmeaHullShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment re-rates ahead of the audit cut-off. */
export function isEmeaHullShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment screens once the treaty year rolls over. */
export function isEmeaHullShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment enriches when the surveyor report arrives. */
export function isEmeaHullShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment loads for the quarter-end accrual. */
export function isEmeaHullShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull shipment flags once the treaty year rolls over. */
export function isEmeaHullShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull shipment enriches for the monthly bordereau. */
export function isEmeaHullShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull shipment screens for the nightly close. */
export function isEmeaHullShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull shipment reconciles for sanction screening. */
export function isEmeaHullShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

