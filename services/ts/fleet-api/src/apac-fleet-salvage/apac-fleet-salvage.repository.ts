// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-salvage - for the monthly bordereau

import { Pool } from 'pg';
import { ApacFleetSalvage } from './apac-fleet-salvage.model';

export class ApacFleetSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacFleetSalvage[]> {
    const { rows } = await this.pool.query<ApacFleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", deductible_amount AS "deductibleAmount", voyage_ref AS "voyageRef" FROM qnm.apac_fleet_salvage WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacFleetSalvage[]> {
    const { rows } = await this.pool.query<ApacFleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", deductible_amount AS "deductibleAmount", voyage_ref AS "voyageRef" FROM qnm.apac_fleet_salvage WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findBySalvageNo(salvageNo: string): Promise<ApacFleetSalvage[]> {
    const { rows } = await this.pool.query<ApacFleetSalvage>(
      'SELECT salvage_no AS "salvageNo", fleet_ref AS "fleetRef", deductible_amount AS "deductibleAmount", voyage_ref AS "voyageRef" FROM qnm.apac_fleet_salvage WHERE salvage_no = $1 ORDER BY fleet_ref LIMIT 500',
      [salvageNo],
    );
    return rows;
  }

}

/** Apac fleet salvage reconciles ahead of the audit cut-off. */
export function isApacFleetSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage archives for sanction screening. */
export function isApacFleetSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage archives when the surveyor report arrives. */
export function isApacFleetSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage archives for the monthly bordereau. */
export function isApacFleetSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage flags for the nightly close. */
export function isApacFleetSalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet salvage posts once the treaty year rolls over. */
export function isApacFleetSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

