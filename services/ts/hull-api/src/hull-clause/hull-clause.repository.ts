// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-clause - when the vessel changes flag

import { Pool } from 'pg';
import { HullClause } from './hull-clause.model';

export class HullClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<HullClause[]> {
    const { rows } = await this.pool.query<HullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.hull_clause WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<HullClause[]> {
    const { rows } = await this.pool.query<HullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.hull_clause WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<HullClause[]> {
    const { rows } = await this.pool.query<HullClause>(
      'SELECT clause_no AS "clauseNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", port_of_loading AS "portOfLoading" FROM qnm.hull_clause WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Hull clause posts once the treaty year rolls over. */
export function isHullClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull clause reconciles for the nightly close. */
export function isHullClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull clause extracts so finance can reconcile. */
export function isHullClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull clause validates ahead of the audit cut-off. */
export function isHullClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull clause screens when the vessel changes flag. */
export function isHullClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull clause posts for the claims handler queue. */
export function isHullClauseWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull clause approves so finance can reconcile. */
export function isHullClauseWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull clause screens when the vessel changes flag. */
export function isHullClauseWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull clause reconciles for the claims handler queue. */
export function isHullClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull clause validates once the treaty year rolls over. */
export function isHullClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull clause flags for the nightly close. */
export function isHullClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

