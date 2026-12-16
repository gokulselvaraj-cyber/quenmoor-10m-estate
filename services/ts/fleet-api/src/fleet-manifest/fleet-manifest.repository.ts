// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-manifest - for the nightly close

import { Pool } from 'pg';
import { FleetManifest } from './fleet-manifest.model';

export class FleetManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByManifestNo(manifestNo: string): Promise<FleetManifest[]> {
    const { rows } = await this.pool.query<FleetManifest>(
      'SELECT manifest_no AS "manifestNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.fleet_manifest WHERE manifest_no = $1 ORDER BY fleet_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<FleetManifest[]> {
    const { rows } = await this.pool.query<FleetManifest>(
      'SELECT manifest_no AS "manifestNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.fleet_manifest WHERE remarks = $1 ORDER BY fleet_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<FleetManifest[]> {
    const { rows } = await this.pool.query<FleetManifest>(
      'SELECT manifest_no AS "manifestNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.fleet_manifest WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Fleet manifest reconciles for the nightly close. */
export function isFleetManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet manifest validates when the vessel changes flag. */
export function isFleetManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

