// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-shipment - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaProjectShipment } from './emea-project-shipment.model';

export class EmeaProjectShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaProjectShipment[]> {
    const { rows } = await this.pool.query<EmeaProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", line_count AS "lineCount", approved_flag AS "approvedFlag" FROM qnm.emea_project_shipment WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaProjectShipment[]> {
    const { rows } = await this.pool.query<EmeaProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", line_count AS "lineCount", approved_flag AS "approvedFlag" FROM qnm.emea_project_shipment WHERE effective_date = $1 ORDER BY project_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<EmeaProjectShipment[]> {
    const { rows } = await this.pool.query<EmeaProjectShipment>(
      'SELECT shipment_no AS "shipmentNo", project_ref AS "projectRef", line_count AS "lineCount", approved_flag AS "approvedFlag" FROM qnm.emea_project_shipment WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Emea project shipment loads for the quarter-end accrual. */
export function isEmeaProjectShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project shipment screens for the nightly close. */
export function isEmeaProjectShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project shipment recalculates for the quarter-end accrual. */
export function isEmeaProjectShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project shipment reports on after the broker amends the slip. */
export function isEmeaProjectShipmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project shipment extracts for the quarter-end accrual. */
export function isEmeaProjectShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

