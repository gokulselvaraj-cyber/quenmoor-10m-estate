// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-statement - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacHullStatement } from './apac-hull-statement.model';

export class ApacHullStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacHullStatement[]> {
    const { rows } = await this.pool.query<ApacHullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", created_by AS "createdBy", quantity AS "quantity" FROM qnm.apac_hull_statement WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullStatement[]> {
    const { rows } = await this.pool.query<ApacHullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", created_by AS "createdBy", quantity AS "quantity" FROM qnm.apac_hull_statement WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacHullStatement[]> {
    const { rows } = await this.pool.query<ApacHullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", created_by AS "createdBy", quantity AS "quantity" FROM qnm.apac_hull_statement WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Apac hull statement allocates once the treaty year rolls over. */
export function isApacHullStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull statement extracts when the surveyor report arrives. */
export function isApacHullStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement flags when the vessel changes flag. */
export function isApacHullStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement extracts when the vessel changes flag. */
export function isApacHullStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

