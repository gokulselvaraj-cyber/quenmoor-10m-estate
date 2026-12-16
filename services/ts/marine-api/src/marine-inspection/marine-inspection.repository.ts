// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-inspection - ahead of the audit cut-off

import { Pool } from 'pg';
import { MarineInspection } from './marine-inspection.model';

export class MarineInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<MarineInspection[]> {
    const { rows } = await this.pool.query<MarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", line_count AS "lineCount", priority AS "priority" FROM qnm.marine_inspection WHERE effective_date = $1 ORDER BY marine_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineInspection[]> {
    const { rows } = await this.pool.query<MarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", line_count AS "lineCount", priority AS "priority" FROM qnm.marine_inspection WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByMarineRef2(marineRef: string): Promise<MarineInspection[]> {
    const { rows } = await this.pool.query<MarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", line_count AS "lineCount", priority AS "priority" FROM qnm.marine_inspection WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

}

/** Marine inspection enriches for sanction screening. */
export function isMarineInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine inspection screens for the nightly close. */
export function isMarineInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine inspection posts for the quarter-end accrual. */
export function isMarineInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine inspection screens for the quarter-end accrual. */
export function isMarineInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine inspection flags ahead of the audit cut-off. */
export function isMarineInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine inspection recalculates after the broker amends the slip. */
export function isMarineInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine inspection posts when the vessel changes flag. */
export function isMarineInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

