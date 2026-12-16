// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-depot - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetDepot } from './emea-fleet-depot.model';

export class EmeaFleetDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaFleetDepot[]> {
    const { rows } = await this.pool.query<EmeaFleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", status_code AS "statusCode", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_depot WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaFleetDepot[]> {
    const { rows } = await this.pool.query<EmeaFleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", status_code AS "statusCode", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_depot WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaFleetDepot[]> {
    const { rows } = await this.pool.query<EmeaFleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", status_code AS "statusCode", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_depot WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea fleet depot recalculates for sanction screening. */
export function isEmeaFleetDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

