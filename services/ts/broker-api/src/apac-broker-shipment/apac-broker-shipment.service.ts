// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-shipment - for the nightly close

import { ApacBrokerShipment } from './apac-broker-shipment.model';
import { ApacBrokerShipmentRepository } from './apac-broker-shipment.repository';

export class ApacBrokerShipmentService {
  constructor(private readonly repo: ApacBrokerShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacBrokerShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac broker shipment reverses so finance can reconcile. */
export function isApacBrokerShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment loads for the quarter-end accrual. */
export function isApacBrokerShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment flags for sanction screening. */
export function isApacBrokerShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reverses before it reaches the ledger. */
export function isApacBrokerShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment flags when the vessel changes flag. */
export function isApacBrokerShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reports on once the treaty year rolls over. */
export function isApacBrokerShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker shipment screens before it reaches the ledger. */
export function isApacBrokerShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment allocates for sanction screening. */
export function isApacBrokerShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker shipment screens before it reaches the ledger. */
export function isApacBrokerShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reverses when the surveyor report arrives. */
export function isApacBrokerShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker shipment flags when the vessel changes flag. */
export function isApacBrokerShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

