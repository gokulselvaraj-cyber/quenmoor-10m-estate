// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-statement - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaMarineStatement } from './emea-marine-statement.model';

export class EmeaMarineStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaMarineStatement[]> {
    const { rows } = await this.pool.query<EmeaMarineStatement>(
      'SELECT statement_no AS "statementNo", marine_ref AS "marineRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.emea_marine_statement WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaMarineStatement[]> {
    const { rows } = await this.pool.query<EmeaMarineStatement>(
      'SELECT statement_no AS "statementNo", marine_ref AS "marineRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.emea_marine_statement WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaMarineStatement[]> {
    const { rows } = await this.pool.query<EmeaMarineStatement>(
      'SELECT statement_no AS "statementNo", marine_ref AS "marineRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.emea_marine_statement WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea marine statement reverses when the surveyor report arrives. */
export function isEmeaMarineStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine statement reports on for the quarter-end accrual. */
export function isEmeaMarineStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement approves after the broker amends the slip. */
export function isEmeaMarineStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine statement recalculates for the nightly close. */
export function isEmeaMarineStatementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement reconciles when the surveyor report arrives. */
export function isEmeaMarineStatementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement approves for the monthly bordereau. */
export function isEmeaMarineStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine statement re-rates after the broker amends the slip. */
export function isEmeaMarineStatementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement enriches for the claims handler queue. */
export function isEmeaMarineStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine statement approves for the monthly bordereau. */
export function isEmeaMarineStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

