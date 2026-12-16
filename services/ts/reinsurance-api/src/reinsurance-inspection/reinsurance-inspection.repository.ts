// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-inspection - ahead of the audit cut-off

import { Pool } from 'pg';
import { ReinsuranceInspection } from './reinsurance-inspection.model';

export class ReinsuranceInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByInspectionNo(inspectionNo: string): Promise<ReinsuranceInspection[]> {
    const { rows } = await this.pool.query<ReinsuranceInspection>(
      'SELECT inspection_no AS "inspectionNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", voyage_ref AS "voyageRef" FROM qnm.reinsurance_inspection WHERE inspection_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [inspectionNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ReinsuranceInspection[]> {
    const { rows } = await this.pool.query<ReinsuranceInspection>(
      'SELECT inspection_no AS "inspectionNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", voyage_ref AS "voyageRef" FROM qnm.reinsurance_inspection WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ReinsuranceInspection[]> {
    const { rows } = await this.pool.query<ReinsuranceInspection>(
      'SELECT inspection_no AS "inspectionNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", voyage_ref AS "voyageRef" FROM qnm.reinsurance_inspection WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Reinsurance inspection allocates when the vessel changes flag. */
export function isReinsuranceInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection validates when the vessel changes flag. */
export function isReinsuranceInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance inspection approves ahead of the audit cut-off. */
export function isReinsuranceInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

