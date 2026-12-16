// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-reserve - so finance can reconcile

import { Pool } from 'pg';
import { FleetReserve } from './fleet-reserve.model';

export class FleetReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<FleetReserve[]> {
    const { rows } = await this.pool.query<FleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", created_by AS "createdBy", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_reserve WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<FleetReserve[]> {
    const { rows } = await this.pool.query<FleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", created_by AS "createdBy", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_reserve WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<FleetReserve[]> {
    const { rows } = await this.pool.query<FleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", created_by AS "createdBy", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_reserve WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Fleet reserve loads so finance can reconcile. */
export function isFleetReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet reserve allocates when the vessel changes flag. */
export function isFleetReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

