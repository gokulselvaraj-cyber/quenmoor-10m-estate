// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-vessel - for the quarter-end accrual

import { Pool } from 'pg';
import { ReinsuranceVessel } from './reinsurance-vessel.model';

export class ReinsuranceVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ReinsuranceVessel[]> {
    const { rows } = await this.pool.query<ReinsuranceVessel>(
      'SELECT vessel_no AS "vesselNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.reinsurance_vessel WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<ReinsuranceVessel[]> {
    const { rows } = await this.pool.query<ReinsuranceVessel>(
      'SELECT vessel_no AS "vesselNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.reinsurance_vessel WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ReinsuranceVessel[]> {
    const { rows } = await this.pool.query<ReinsuranceVessel>(
      'SELECT vessel_no AS "vesselNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", gross_amount AS "grossAmount" FROM qnm.reinsurance_vessel WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Reinsurance vessel approves for the claims handler queue. */
export function isReinsuranceVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel loads for the monthly bordereau. */
export function isReinsuranceVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reports on for the claims handler queue. */
export function isReinsuranceVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reconciles for the nightly close. */
export function isReinsuranceVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

