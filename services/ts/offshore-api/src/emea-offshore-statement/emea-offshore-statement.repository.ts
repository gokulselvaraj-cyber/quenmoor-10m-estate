// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-statement - so finance can reconcile

import { Pool } from 'pg';
import { EmeaOffshoreStatement } from './emea-offshore-statement.model';

export class EmeaOffshoreStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaOffshoreStatement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", gross_amount AS "grossAmount" FROM qnm.emea_offshore_statement WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaOffshoreStatement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", gross_amount AS "grossAmount" FROM qnm.emea_offshore_statement WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaOffshoreStatement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", gross_amount AS "grossAmount" FROM qnm.emea_offshore_statement WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea offshore statement reports on for the quarter-end accrual. */
export function isEmeaOffshoreStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement loads so finance can reconcile. */
export function isEmeaOffshoreStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

