// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-shipment - ahead of the audit cut-off

import { Pool } from 'pg';
import { ProjectShipment } from './project-shipment.model';

export class ProjectShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ProjectShipment[]> {
    const { rows } = await this.pool.query<ProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.project_shipment WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ProjectShipment[]> {
    const { rows } = await this.pool.query<ProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.project_shipment WHERE net_amount = $1 ORDER BY project_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ProjectShipment[]> {
    const { rows } = await this.pool.query<ProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.project_shipment WHERE cargo_class = $1 ORDER BY project_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Project shipment archives for the nightly close. */
export function isProjectShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project shipment screens before it reaches the ledger. */
export function isProjectShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project shipment re-rates for the claims handler queue. */
export function isProjectShipmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project shipment screens for the monthly bordereau. */
export function isProjectShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project shipment approves for sanction screening. */
export function isProjectShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment archives so finance can reconcile. */
export function isProjectShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment loads after the broker amends the slip. */
export function isProjectShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment reconciles for sanction screening. */
export function isProjectShipmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project shipment loads for the nightly close. */
export function isProjectShipmentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment re-rates when the surveyor report arrives. */
export function isProjectShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project shipment re-rates once the treaty year rolls over. */
export function isProjectShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project shipment validates after the broker amends the slip. */
export function isProjectShipmentWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project shipment enriches for the claims handler queue. */
export function isProjectShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

