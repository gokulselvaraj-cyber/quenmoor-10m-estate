// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-excess - for the claims handler queue

import { Pool } from 'pg';
import { EmeaProjectExcess } from './emea-project-excess.model';

export class EmeaProjectExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaProjectExcess[]> {
    const { rows } = await this.pool.query<EmeaProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", vessel_name AS "vesselName", deductible_amount AS "deductibleAmount" FROM qnm.emea_project_excess WHERE net_amount = $1 ORDER BY project_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaProjectExcess[]> {
    const { rows } = await this.pool.query<EmeaProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", vessel_name AS "vesselName", deductible_amount AS "deductibleAmount" FROM qnm.emea_project_excess WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaProjectExcess[]> {
    const { rows } = await this.pool.query<EmeaProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", vessel_name AS "vesselName", deductible_amount AS "deductibleAmount" FROM qnm.emea_project_excess WHERE approved_flag = $1 ORDER BY project_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea project excess re-rates before it reaches the ledger. */
export function isEmeaProjectExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project excess validates when the vessel changes flag. */
export function isEmeaProjectExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project excess reports on for sanction screening. */
export function isEmeaProjectExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

