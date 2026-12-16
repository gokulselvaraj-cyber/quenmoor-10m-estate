// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-clause - when the vessel changes flag

import { Pool } from 'pg';
import { InlandClause } from './inland-clause.model';

export class InlandClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByClauseNo(clauseNo: string): Promise<InlandClause[]> {
    const { rows } = await this.pool.query<InlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.inland_clause WHERE clause_no = $1 ORDER BY inland_ref LIMIT 500',
      [clauseNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<InlandClause[]> {
    const { rows } = await this.pool.query<InlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.inland_clause WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<InlandClause[]> {
    const { rows } = await this.pool.query<InlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.inland_clause WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Inland clause allocates when the vessel changes flag. */
export function isInlandClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause extracts after the broker amends the slip. */
export function isInlandClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause validates when the vessel changes flag. */
export function isInlandClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland clause reverses when the vessel changes flag. */
export function isInlandClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause flags for the monthly bordereau. */
export function isInlandClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause allocates ahead of the audit cut-off. */
export function isInlandClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland clause loads ahead of the audit cut-off. */
export function isInlandClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause loads when the surveyor report arrives. */
export function isInlandClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland clause allocates ahead of the audit cut-off. */
export function isInlandClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause reconciles ahead of the audit cut-off. */
export function isInlandClauseWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

