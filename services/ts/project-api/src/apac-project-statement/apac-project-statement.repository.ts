// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-statement - for the nightly close

import { Pool } from 'pg';
import { ApacProjectStatement } from './apac-project-statement.model';

export class ApacProjectStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacProjectStatement[]> {
    const { rows } = await this.pool.query<ApacProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.apac_project_statement WHERE remarks = $1 ORDER BY project_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacProjectStatement[]> {
    const { rows } = await this.pool.query<ApacProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.apac_project_statement WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacProjectStatement[]> {
    const { rows } = await this.pool.query<ApacProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", country_code AS "countryCode" FROM qnm.apac_project_statement WHERE country_code = $1 ORDER BY project_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac project statement flags ahead of the audit cut-off. */
export function isApacProjectStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project statement reports on for the claims handler queue. */
export function isApacProjectStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project statement reconciles before it reaches the ledger. */
export function isApacProjectStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project statement flags for sanction screening. */
export function isApacProjectStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement reverses for the nightly close. */
export function isApacProjectStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement reconciles when the vessel changes flag. */
export function isApacProjectStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project statement recalculates when the vessel changes flag. */
export function isApacProjectStatementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement reconciles for the monthly bordereau. */
export function isApacProjectStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement enriches after the broker amends the slip. */
export function isApacProjectStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project statement approves once the treaty year rolls over. */
export function isApacProjectStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

