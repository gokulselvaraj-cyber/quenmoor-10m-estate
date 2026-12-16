// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-statement - ahead of the audit cut-off

import { Pool } from 'pg';
import { LiabilityStatement } from './liability-statement.model';

export class LiabilityStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<LiabilityStatement[]> {
    const { rows } = await this.pool.query<LiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.liability_statement WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<LiabilityStatement[]> {
    const { rows } = await this.pool.query<LiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.liability_statement WHERE contact_email = $1 ORDER BY liability_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<LiabilityStatement[]> {
    const { rows } = await this.pool.query<LiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.liability_statement WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Liability statement approves so finance can reconcile. */
export function isLiabilityStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability statement reconciles so finance can reconcile. */
export function isLiabilityStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability statement validates ahead of the audit cut-off. */
export function isLiabilityStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability statement re-rates before it reaches the ledger. */
export function isLiabilityStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

