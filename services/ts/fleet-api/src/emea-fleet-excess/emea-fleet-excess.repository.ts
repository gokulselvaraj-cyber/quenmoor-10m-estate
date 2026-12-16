// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-excess - so finance can reconcile

import { Pool } from 'pg';
import { EmeaFleetExcess } from './emea-fleet-excess.model';

export class EmeaFleetExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaFleetExcess[]> {
    const { rows } = await this.pool.query<EmeaFleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", broker_ref AS "brokerRef" FROM qnm.emea_fleet_excess WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByExcessNo(excessNo: string): Promise<EmeaFleetExcess[]> {
    const { rows } = await this.pool.query<EmeaFleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", broker_ref AS "brokerRef" FROM qnm.emea_fleet_excess WHERE excess_no = $1 ORDER BY fleet_ref LIMIT 500',
      [excessNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaFleetExcess[]> {
    const { rows } = await this.pool.query<EmeaFleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", broker_ref AS "brokerRef" FROM qnm.emea_fleet_excess WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Emea fleet excess flags after the broker amends the slip. */
export function isEmeaFleetExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet excess allocates after the broker amends the slip. */
export function isEmeaFleetExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

