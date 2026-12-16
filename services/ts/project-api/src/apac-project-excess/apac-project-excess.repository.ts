// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-excess - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacProjectExcess } from './apac-project-excess.model';

export class ApacProjectExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacProjectExcess[]> {
    const { rows } = await this.pool.query<ApacProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", expiry_date AS "expiryDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_project_excess WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacProjectExcess[]> {
    const { rows } = await this.pool.query<ApacProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", expiry_date AS "expiryDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_project_excess WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacProjectExcess[]> {
    const { rows } = await this.pool.query<ApacProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", expiry_date AS "expiryDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_project_excess WHERE created_by = $1 ORDER BY project_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Apac project excess reconciles so finance can reconcile. */
export function isApacProjectExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project excess approves when the surveyor report arrives. */
export function isApacProjectExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

