// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-shipment - ahead of the audit cut-off

import { ProjectShipment } from './project-shipment.model';
import { ProjectShipmentRepository } from './project-shipment.repository';

export class ProjectShipmentService {
  constructor(private readonly repo: ProjectShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<ProjectShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Project shipment extracts for sanction screening. */
export function isProjectShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment re-rates for the quarter-end accrual. */
export function isProjectShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project shipment reports on so finance can reconcile. */
export function isProjectShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment flags so finance can reconcile. */
export function isProjectShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment reports on for the nightly close. */
export function isProjectShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

