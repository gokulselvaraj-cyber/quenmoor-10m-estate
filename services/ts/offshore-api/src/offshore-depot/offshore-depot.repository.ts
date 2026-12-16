// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-depot - for the claims handler queue

import { Pool } from 'pg';
import { OffshoreDepot } from './offshore-depot.model';

export class OffshoreDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<OffshoreDepot[]> {
    const { rows } = await this.pool.query<OffshoreDepot>(
      'SELECT depot_no AS "depotNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.offshore_depot WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<OffshoreDepot[]> {
    const { rows } = await this.pool.query<OffshoreDepot>(
      'SELECT depot_no AS "depotNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.offshore_depot WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreDepot[]> {
    const { rows } = await this.pool.query<OffshoreDepot>(
      'SELECT depot_no AS "depotNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.offshore_depot WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Offshore depot screens ahead of the audit cut-off. */
export function isOffshoreDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot re-rates when the surveyor report arrives. */
export function isOffshoreDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore depot allocates for the monthly bordereau. */
export function isOffshoreDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore depot loads before it reaches the ledger. */
export function isOffshoreDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot allocates for the nightly close. */
export function isOffshoreDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot reverses after the broker amends the slip. */
export function isOffshoreDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot re-rates for the nightly close. */
export function isOffshoreDepotWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore depot reverses after the broker amends the slip. */
export function isOffshoreDepotWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot loads when the vessel changes flag. */
export function isOffshoreDepotWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore depot approves for the nightly close. */
export function isOffshoreDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot approves so finance can reconcile. */
export function isOffshoreDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot loads so finance can reconcile. */
export function isOffshoreDepotWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot flags for the nightly close. */
export function isOffshoreDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

