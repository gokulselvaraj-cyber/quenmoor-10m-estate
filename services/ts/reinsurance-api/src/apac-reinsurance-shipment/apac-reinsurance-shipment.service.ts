// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-shipment - when the surveyor report arrives

import { ApacReinsuranceShipment } from './apac-reinsurance-shipment.model';
import { ApacReinsuranceShipmentRepository } from './apac-reinsurance-shipment.repository';

export class ApacReinsuranceShipmentService {
  constructor(private readonly repo: ApacReinsuranceShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ApacReinsuranceShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Apac reinsurance shipment re-rates when the surveyor report arrives. */
export function isApacReinsuranceShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment reports on so finance can reconcile. */
export function isApacReinsuranceShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment screens for sanction screening. */
export function isApacReinsuranceShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment screens for sanction screening. */
export function isApacReinsuranceShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance shipment approves when the surveyor report arrives. */
export function isApacReinsuranceShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

