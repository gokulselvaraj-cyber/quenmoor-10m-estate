// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-vessel - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaReinsuranceVessel } from './emea-reinsurance-vessel.model';

export class EmeaReinsuranceVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaReinsuranceVessel[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceVessel>(
      'SELECT vessel_no AS "vesselNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", rate_pct AS "ratePct" FROM qnm.emea_reinsurance_vessel WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<EmeaReinsuranceVessel[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceVessel>(
      'SELECT vessel_no AS "vesselNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", rate_pct AS "ratePct" FROM qnm.emea_reinsurance_vessel WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByVesselNo(vesselNo: string): Promise<EmeaReinsuranceVessel[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceVessel>(
      'SELECT vessel_no AS "vesselNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", rate_pct AS "ratePct" FROM qnm.emea_reinsurance_vessel WHERE vessel_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [vesselNo],
    );
    return rows;
  }

}

/** Emea reinsurance vessel reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel approves for sanction screening. */
export function isEmeaReinsuranceVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel reconciles when the vessel changes flag. */
export function isEmeaReinsuranceVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

