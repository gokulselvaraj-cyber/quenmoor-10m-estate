// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-clause - for the nightly close

import { Pool } from 'pg';
import { ApacHullClause } from './apac-hull-clause.model';

export class ApacHullClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacHullClause[]> {
    const { rows } = await this.pool.query<ApacHullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", country_code AS "countryCode", net_amount AS "netAmount" FROM qnm.apac_hull_clause WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<ApacHullClause[]> {
    const { rows } = await this.pool.query<ApacHullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", country_code AS "countryCode", net_amount AS "netAmount" FROM qnm.apac_hull_clause WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacHullClause[]> {
    const { rows } = await this.pool.query<ApacHullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", country_code AS "countryCode", net_amount AS "netAmount" FROM qnm.apac_hull_clause WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac hull clause approves for the claims handler queue. */
export function isApacHullClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause allocates ahead of the audit cut-off. */
export function isApacHullClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause allocates for the monthly bordereau. */
export function isApacHullClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull clause extracts so finance can reconcile. */
export function isApacHullClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause reverses for the claims handler queue. */
export function isApacHullClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull clause re-rates before it reaches the ledger. */
export function isApacHullClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause reverses for sanction screening. */
export function isApacHullClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause archives for sanction screening. */
export function isApacHullClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause archives when the surveyor report arrives. */
export function isApacHullClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause reports on when the surveyor report arrives. */
export function isApacHullClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause extracts after the broker amends the slip. */
export function isApacHullClauseWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull clause posts for sanction screening. */
export function isApacHullClauseWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause approves before it reaches the ledger. */
export function isApacHullClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

