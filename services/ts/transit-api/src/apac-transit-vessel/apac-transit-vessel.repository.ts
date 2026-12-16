// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-vessel - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacTransitVessel } from './apac-transit-vessel.model';

export class ApacTransitVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<ApacTransitVessel[]> {
    const { rows } = await this.pool.query<ApacTransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", priority AS "priority" FROM qnm.apac_transit_vessel WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

  async findByVesselNo(vesselNo: string): Promise<ApacTransitVessel[]> {
    const { rows } = await this.pool.query<ApacTransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", priority AS "priority" FROM qnm.apac_transit_vessel WHERE vessel_no = $1 ORDER BY transit_ref LIMIT 500',
      [vesselNo],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacTransitVessel[]> {
    const { rows } = await this.pool.query<ApacTransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", priority AS "priority" FROM qnm.apac_transit_vessel WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac transit vessel approves for the nightly close. */
export function isApacTransitVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit vessel reconciles so finance can reconcile. */
export function isApacTransitVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

