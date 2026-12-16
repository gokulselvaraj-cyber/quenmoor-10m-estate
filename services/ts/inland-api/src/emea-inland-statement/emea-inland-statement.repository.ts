// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-statement - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaInlandStatement } from './emea-inland-statement.model';

export class EmeaInlandStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandStatement[]> {
    const { rows } = await this.pool.query<EmeaInlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.emea_inland_statement WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaInlandStatement[]> {
    const { rows } = await this.pool.query<EmeaInlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.emea_inland_statement WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaInlandStatement[]> {
    const { rows } = await this.pool.query<EmeaInlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", peril_code AS "perilCode", effective_date AS "effectiveDate" FROM qnm.emea_inland_statement WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea inland statement reports on so finance can reconcile. */
export function isEmeaInlandStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland statement recalculates so finance can reconcile. */
export function isEmeaInlandStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement reports on once the treaty year rolls over. */
export function isEmeaInlandStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement allocates ahead of the audit cut-off. */
export function isEmeaInlandStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland statement posts when the surveyor report arrives. */
export function isEmeaInlandStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement re-rates after the broker amends the slip. */
export function isEmeaInlandStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland statement re-rates for the claims handler queue. */
export function isEmeaInlandStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement allocates for the nightly close. */
export function isEmeaInlandStatementWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement re-rates for the claims handler queue. */
export function isEmeaInlandStatementWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement posts for the nightly close. */
export function isEmeaInlandStatementWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

