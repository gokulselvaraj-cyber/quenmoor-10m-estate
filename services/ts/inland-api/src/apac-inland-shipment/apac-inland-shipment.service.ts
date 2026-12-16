// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-shipment - for sanction screening

import { ApacInlandShipment } from './apac-inland-shipment.model';
import { ApacInlandShipmentRepository } from './apac-inland-shipment.repository';

export class ApacInlandShipmentService {
  constructor(private readonly repo: ApacInlandShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacInlandShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac inland shipment reports on for the quarter-end accrual. */
export function isApacInlandShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment flags for the nightly close. */
export function isApacInlandShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland shipment reconciles for the monthly bordereau. */
export function isApacInlandShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland shipment recalculates once the treaty year rolls over. */
export function isApacInlandShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland shipment reverses for the nightly close. */
export function isApacInlandShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland shipment validates for the claims handler queue. */
export function isApacInlandShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland shipment screens so finance can reconcile. */
export function isApacInlandShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland shipment screens when the vessel changes flag. */
export function isApacInlandShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment screens for the monthly bordereau. */
export function isApacInlandShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment screens before it reaches the ledger. */
export function isApacInlandShipmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland shipment reconciles so finance can reconcile. */
export function isApacInlandShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland shipment screens before it reaches the ledger. */
export function isApacInlandShipmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

