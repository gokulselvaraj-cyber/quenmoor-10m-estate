// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-peril - for the nightly close

import { Pool } from 'pg';
import { ApacCargoPeril } from './apac-cargo-peril.model';

export class ApacCargoPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacCargoPeril[]> {
    const { rows } = await this.pool.query<ApacCargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", rate_pct AS "ratePct" FROM qnm.apac_cargo_peril WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacCargoPeril[]> {
    const { rows } = await this.pool.query<ApacCargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", rate_pct AS "ratePct" FROM qnm.apac_cargo_peril WHERE priority = $1 ORDER BY cargo_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacCargoPeril[]> {
    const { rows } = await this.pool.query<ApacCargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", rate_pct AS "ratePct" FROM qnm.apac_cargo_peril WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac cargo peril reports on for sanction screening. */
export function isApacCargoPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril screens so finance can reconcile. */
export function isApacCargoPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril archives when the vessel changes flag. */
export function isApacCargoPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril posts when the vessel changes flag. */
export function isApacCargoPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril flags for sanction screening. */
export function isApacCargoPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril archives for the quarter-end accrual. */
export function isApacCargoPerilWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

