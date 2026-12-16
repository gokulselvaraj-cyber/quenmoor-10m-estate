// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-excess - for the nightly close

import { Pool } from 'pg';
import { ApacMarineExcess } from './apac-marine-excess.model';

export class ApacMarineExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacMarineExcess[]> {
    const { rows } = await this.pool.query<ApacMarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.apac_marine_excess WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacMarineExcess[]> {
    const { rows } = await this.pool.query<ApacMarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.apac_marine_excess WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacMarineExcess[]> {
    const { rows } = await this.pool.query<ApacMarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.apac_marine_excess WHERE effective_date = $1 ORDER BY marine_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac marine excess reconciles ahead of the audit cut-off. */
export function isApacMarineExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess archives for sanction screening. */
export function isApacMarineExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess validates for sanction screening. */
export function isApacMarineExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess loads for sanction screening. */
export function isApacMarineExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess validates for the nightly close. */
export function isApacMarineExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

