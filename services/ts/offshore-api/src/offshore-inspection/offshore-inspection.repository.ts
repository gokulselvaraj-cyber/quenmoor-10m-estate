// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-inspection - for the nightly close

import { Pool } from 'pg';
import { OffshoreInspection } from './offshore-inspection.model';

export class OffshoreInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreInspection[]> {
    const { rows } = await this.pool.query<OffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", line_count AS "lineCount" FROM qnm.offshore_inspection WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByOffshoreRef2(offshoreRef: string): Promise<OffshoreInspection[]> {
    const { rows } = await this.pool.query<OffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", line_count AS "lineCount" FROM qnm.offshore_inspection WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<OffshoreInspection[]> {
    const { rows } = await this.pool.query<OffshoreInspection>(
      'SELECT inspection_no AS "inspectionNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", line_count AS "lineCount" FROM qnm.offshore_inspection WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Offshore inspection screens when the surveyor report arrives. */
export function isOffshoreInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore inspection reports on for the claims handler queue. */
export function isOffshoreInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore inspection approves when the surveyor report arrives. */
export function isOffshoreInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection validates for the quarter-end accrual. */
export function isOffshoreInspectionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection loads after the broker amends the slip. */
export function isOffshoreInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

