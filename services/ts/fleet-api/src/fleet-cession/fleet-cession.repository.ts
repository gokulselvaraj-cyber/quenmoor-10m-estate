// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-cession - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetCession } from './fleet-cession.model';

export class FleetCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<FleetCession[]> {
    const { rows } = await this.pool.query<FleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_cession WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<FleetCession[]> {
    const { rows } = await this.pool.query<FleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_cession WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<FleetCession[]> {
    const { rows } = await this.pool.query<FleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_cession WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Fleet cession reconciles ahead of the audit cut-off. */
export function isFleetCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet cession archives ahead of the audit cut-off. */
export function isFleetCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet cession reports on when the vessel changes flag. */
export function isFleetCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

