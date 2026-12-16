// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-vessel - for the claims handler queue

import { Pool } from 'pg';
import { ApacMarineVessel } from './apac-marine-vessel.model';

export class ApacMarineVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<ApacMarineVessel[]> {
    const { rows } = await this.pool.query<ApacMarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_marine_vessel WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacMarineVessel[]> {
    const { rows } = await this.pool.query<ApacMarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_marine_vessel WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacMarineVessel[]> {
    const { rows } = await this.pool.query<ApacMarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_marine_vessel WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac marine vessel posts when the surveyor report arrives. */
export function isApacMarineVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine vessel allocates for the claims handler queue. */
export function isApacMarineVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel approves once the treaty year rolls over. */
export function isApacMarineVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

