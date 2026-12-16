// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-adjuster - for the nightly close

import { Pool } from 'pg';
import { FleetAdjuster } from './fleet-adjuster.model';

export class FleetAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<FleetAdjuster[]> {
    const { rows } = await this.pool.query<FleetAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", gross_amount AS "grossAmount" FROM qnm.fleet_adjuster WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<FleetAdjuster[]> {
    const { rows } = await this.pool.query<FleetAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", gross_amount AS "grossAmount" FROM qnm.fleet_adjuster WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<FleetAdjuster[]> {
    const { rows } = await this.pool.query<FleetAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", gross_amount AS "grossAmount" FROM qnm.fleet_adjuster WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Fleet adjuster allocates for the claims handler queue. */
export function isFleetAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet adjuster loads for sanction screening. */
export function isFleetAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

