// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-accumulation - when the vessel changes flag

import { Pool } from 'pg';
import { FleetAccumulation } from './fleet-accumulation.model';

export class FleetAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<FleetAccumulation[]> {
    const { rows } = await this.pool.query<FleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.fleet_accumulation WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<FleetAccumulation[]> {
    const { rows } = await this.pool.query<FleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.fleet_accumulation WHERE line_count = $1 ORDER BY fleet_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<FleetAccumulation[]> {
    const { rows } = await this.pool.query<FleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.fleet_accumulation WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Fleet accumulation archives once the treaty year rolls over. */
export function isFleetAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet accumulation screens before it reaches the ledger. */
export function isFleetAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet accumulation validates so finance can reconcile. */
export function isFleetAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

