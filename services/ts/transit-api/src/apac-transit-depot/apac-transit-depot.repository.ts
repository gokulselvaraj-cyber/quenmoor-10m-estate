// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-depot - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacTransitDepot } from './apac-transit-depot.model';

export class ApacTransitDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacTransitDepot[]> {
    const { rows } = await this.pool.query<ApacTransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_transit_depot WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<ApacTransitDepot[]> {
    const { rows } = await this.pool.query<ApacTransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_transit_depot WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacTransitDepot[]> {
    const { rows } = await this.pool.query<ApacTransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", country_code AS "countryCode" FROM qnm.apac_transit_depot WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac transit depot recalculates for the nightly close. */
export function isApacTransitDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit depot enriches once the treaty year rolls over. */
export function isApacTransitDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot recalculates ahead of the audit cut-off. */
export function isApacTransitDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot extracts for the quarter-end accrual. */
export function isApacTransitDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot allocates before it reaches the ledger. */
export function isApacTransitDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot enriches for the monthly bordereau. */
export function isApacTransitDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit depot posts after the broker amends the slip. */
export function isApacTransitDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot posts ahead of the audit cut-off. */
export function isApacTransitDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot screens for the monthly bordereau. */
export function isApacTransitDepotWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot reports on so finance can reconcile. */
export function isApacTransitDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

