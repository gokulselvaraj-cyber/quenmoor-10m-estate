// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-statement - so finance can reconcile

import { Pool } from 'pg';
import { ApacReinsuranceStatement } from './apac-reinsurance-statement.model';

export class ApacReinsuranceStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacReinsuranceStatement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_statement WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceStatement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_statement WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacReinsuranceStatement[]> {
    const { rows } = await this.pool.query<ApacReinsuranceStatement>(
      'SELECT statement_no AS "statementNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_statement WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac reinsurance statement screens before it reaches the ledger. */
export function isApacReinsuranceStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement loads for sanction screening. */
export function isApacReinsuranceStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement enriches for sanction screening. */
export function isApacReinsuranceStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement loads when the vessel changes flag. */
export function isApacReinsuranceStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement reverses once the treaty year rolls over. */
export function isApacReinsuranceStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement flags for the quarter-end accrual. */
export function isApacReinsuranceStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement validates when the vessel changes flag. */
export function isApacReinsuranceStatementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

