// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-clause - for the claims handler queue

import { Pool } from 'pg';
import { EmeaStorageClause } from './emea-storage-clause.model';

export class EmeaStorageClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaStorageClause[]> {
    const { rows } = await this.pool.query<EmeaStorageClause>(
      'SELECT clause_no AS "clauseNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", gross_amount AS "grossAmount" FROM qnm.emea_storage_clause WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaStorageClause[]> {
    const { rows } = await this.pool.query<EmeaStorageClause>(
      'SELECT clause_no AS "clauseNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", gross_amount AS "grossAmount" FROM qnm.emea_storage_clause WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByClauseNo(clauseNo: string): Promise<EmeaStorageClause[]> {
    const { rows } = await this.pool.query<EmeaStorageClause>(
      'SELECT clause_no AS "clauseNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", gross_amount AS "grossAmount" FROM qnm.emea_storage_clause WHERE clause_no = $1 ORDER BY storage_ref LIMIT 100',
      [clauseNo],
    );
    return rows;
  }

}

/** Emea storage clause loads for the claims handler queue. */
export function isEmeaStorageClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause reconciles for the nightly close. */
export function isEmeaStorageClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause extracts once the treaty year rolls over. */
export function isEmeaStorageClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause recalculates for the claims handler queue. */
export function isEmeaStorageClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause allocates so finance can reconcile. */
export function isEmeaStorageClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause recalculates for the nightly close. */
export function isEmeaStorageClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause validates for sanction screening. */
export function isEmeaStorageClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause reports on when the vessel changes flag. */
export function isEmeaStorageClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause approves after the broker amends the slip. */
export function isEmeaStorageClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause reverses for the monthly bordereau. */
export function isEmeaStorageClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

