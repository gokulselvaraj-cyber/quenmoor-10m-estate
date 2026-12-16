// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-allocation - for the nightly close

import { Pool } from 'pg';
import { ApacProjectAllocation } from './apac-project-allocation.model';

export class ApacProjectAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacProjectAllocation[]> {
    const { rows } = await this.pool.query<ApacProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_project_allocation WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacProjectAllocation[]> {
    const { rows } = await this.pool.query<ApacProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_project_allocation WHERE sum_insured = $1 ORDER BY project_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacProjectAllocation[]> {
    const { rows } = await this.pool.query<ApacProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_project_allocation WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac project allocation reverses for the claims handler queue. */
export function isApacProjectAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project allocation approves for sanction screening. */
export function isApacProjectAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

