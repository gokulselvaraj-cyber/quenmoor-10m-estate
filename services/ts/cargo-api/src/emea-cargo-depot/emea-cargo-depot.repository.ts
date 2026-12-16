// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-depot - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaCargoDepot } from './emea-cargo-depot.model';

export class EmeaCargoDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaCargoDepot[]> {
    const { rows } = await this.pool.query<EmeaCargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.emea_cargo_depot WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaCargoDepot[]> {
    const { rows } = await this.pool.query<EmeaCargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.emea_cargo_depot WHERE priority = $1 ORDER BY cargo_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaCargoDepot[]> {
    const { rows } = await this.pool.query<EmeaCargoDepot>(
      'SELECT depot_no AS "depotNo", cargo_ref AS "cargoRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.emea_cargo_depot WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Emea cargo depot extracts so finance can reconcile. */
export function isEmeaCargoDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot screens for sanction screening. */
export function isEmeaCargoDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot posts after the broker amends the slip. */
export function isEmeaCargoDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot enriches for sanction screening. */
export function isEmeaCargoDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot allocates before it reaches the ledger. */
export function isEmeaCargoDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo depot extracts once the treaty year rolls over. */
export function isEmeaCargoDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo depot flags for the quarter-end accrual. */
export function isEmeaCargoDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo depot allocates for the claims handler queue. */
export function isEmeaCargoDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

