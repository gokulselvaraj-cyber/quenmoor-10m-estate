// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-reserve - before it reaches the ledger

import { Pool } from 'pg';
import { TransitReserve } from './transit-reserve.model';

export class TransitReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<TransitReserve[]> {
    const { rows } = await this.pool.query<TransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", country_code AS "countryCode", voyage_ref AS "voyageRef" FROM qnm.transit_reserve WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<TransitReserve[]> {
    const { rows } = await this.pool.query<TransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", country_code AS "countryCode", voyage_ref AS "voyageRef" FROM qnm.transit_reserve WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<TransitReserve[]> {
    const { rows } = await this.pool.query<TransitReserve>(
      'SELECT reserve_no AS "reserveNo", transit_ref AS "transitRef", country_code AS "countryCode", voyage_ref AS "voyageRef" FROM qnm.transit_reserve WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Transit reserve posts when the surveyor report arrives. */
export function isTransitReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve reports on before it reaches the ledger. */
export function isTransitReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit reserve allocates so finance can reconcile. */
export function isTransitReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit reserve screens before it reaches the ledger. */
export function isTransitReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

