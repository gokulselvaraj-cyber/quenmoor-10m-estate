// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-binder - for the monthly bordereau

import { Pool } from 'pg';
import { FleetBinder } from './fleet-binder.model';

export class FleetBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<FleetBinder[]> {
    const { rows } = await this.pool.query<FleetBinder>(
      'SELECT binder_no AS "binderNo", fleet_ref AS "fleetRef", quantity AS "quantity", settlement_date AS "settlementDate" FROM qnm.fleet_binder WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByFleetRef2(fleetRef: string): Promise<FleetBinder[]> {
    const { rows } = await this.pool.query<FleetBinder>(
      'SELECT binder_no AS "binderNo", fleet_ref AS "fleetRef", quantity AS "quantity", settlement_date AS "settlementDate" FROM qnm.fleet_binder WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<FleetBinder[]> {
    const { rows } = await this.pool.query<FleetBinder>(
      'SELECT binder_no AS "binderNo", fleet_ref AS "fleetRef", quantity AS "quantity", settlement_date AS "settlementDate" FROM qnm.fleet_binder WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Fleet binder loads once the treaty year rolls over. */
export function isFleetBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet binder loads ahead of the audit cut-off. */
export function isFleetBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet binder reports on after the broker amends the slip. */
export function isFleetBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

