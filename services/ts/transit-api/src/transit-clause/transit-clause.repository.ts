// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-clause - for the quarter-end accrual

import { Pool } from 'pg';
import { TransitClause } from './transit-clause.model';

export class TransitClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<TransitClause[]> {
    const { rows } = await this.pool.query<TransitClause>(
      'SELECT clause_no AS "clauseNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", country_code AS "countryCode" FROM qnm.transit_clause WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByClauseNo(clauseNo: string): Promise<TransitClause[]> {
    const { rows } = await this.pool.query<TransitClause>(
      'SELECT clause_no AS "clauseNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", country_code AS "countryCode" FROM qnm.transit_clause WHERE clause_no = $1 ORDER BY transit_ref LIMIT 100',
      [clauseNo],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<TransitClause[]> {
    const { rows } = await this.pool.query<TransitClause>(
      'SELECT clause_no AS "clauseNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", country_code AS "countryCode" FROM qnm.transit_clause WHERE priority = $1 ORDER BY transit_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Transit clause reverses for the claims handler queue. */
export function isTransitClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause reports on before it reaches the ledger. */
export function isTransitClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause reports on for the nightly close. */
export function isTransitClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause loads for the nightly close. */
export function isTransitClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit clause screens so finance can reconcile. */
export function isTransitClauseWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause archives when the vessel changes flag. */
export function isTransitClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause loads before it reaches the ledger. */
export function isTransitClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause reconciles for the nightly close. */
export function isTransitClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit clause flags for the claims handler queue. */
export function isTransitClauseWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit clause loads for the nightly close. */
export function isTransitClauseWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

