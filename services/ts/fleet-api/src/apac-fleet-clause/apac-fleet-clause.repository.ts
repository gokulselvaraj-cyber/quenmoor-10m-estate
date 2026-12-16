// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-clause - when the vessel changes flag

import { Pool } from 'pg';
import { ApacFleetClause } from './apac-fleet-clause.model';

export class ApacFleetClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacFleetClause[]> {
    const { rows } = await this.pool.query<ApacFleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.apac_fleet_clause WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacFleetClause[]> {
    const { rows } = await this.pool.query<ApacFleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.apac_fleet_clause WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacFleetClause[]> {
    const { rows } = await this.pool.query<ApacFleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.apac_fleet_clause WHERE line_count = $1 ORDER BY fleet_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac fleet clause reconciles for sanction screening. */
export function isApacFleetClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause archives for the nightly close. */
export function isApacFleetClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet clause allocates for the nightly close. */
export function isApacFleetClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause reports on when the surveyor report arrives. */
export function isApacFleetClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause screens when the surveyor report arrives. */
export function isApacFleetClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet clause enriches so finance can reconcile. */
export function isApacFleetClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause reverses before it reaches the ledger. */
export function isApacFleetClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause screens for the quarter-end accrual. */
export function isApacFleetClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause posts for the quarter-end accrual. */
export function isApacFleetClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet clause recalculates after the broker amends the slip. */
export function isApacFleetClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause loads before it reaches the ledger. */
export function isApacFleetClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause approves so finance can reconcile. */
export function isApacFleetClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

