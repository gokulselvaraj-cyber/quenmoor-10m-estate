// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-salvage - for the quarter-end accrual

import { Pool } from 'pg';
import { FleetSalvage } from './fleet-salvage.model';

export class FleetSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<FleetSalvage[]> {
    const { rows } = await this.pool.query<FleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.fleet_salvage WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<FleetSalvage[]> {
    const { rows } = await this.pool.query<FleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.fleet_salvage WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<FleetSalvage[]> {
    const { rows } = await this.pool.query<FleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.fleet_salvage WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Fleet salvage approves for sanction screening. */
export function isFleetSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet salvage enriches for the quarter-end accrual. */
export function isFleetSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

