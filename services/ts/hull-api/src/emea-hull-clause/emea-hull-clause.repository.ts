// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-clause - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaHullClause } from './emea-hull-clause.model';

export class EmeaHullClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<EmeaHullClause[]> {
    const { rows } = await this.pool.query<EmeaHullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_clause WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaHullClause[]> {
    const { rows } = await this.pool.query<EmeaHullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_clause WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaHullClause[]> {
    const { rows } = await this.pool.query<EmeaHullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.emea_hull_clause WHERE contact_email = $1 ORDER BY hull_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea hull clause re-rates ahead of the audit cut-off. */
export function isEmeaHullClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause posts when the surveyor report arrives. */
export function isEmeaHullClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull clause reports on when the surveyor report arrives. */
export function isEmeaHullClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull clause flags when the surveyor report arrives. */
export function isEmeaHullClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

