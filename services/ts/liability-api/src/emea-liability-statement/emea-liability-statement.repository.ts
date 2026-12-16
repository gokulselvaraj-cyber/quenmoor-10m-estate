// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-statement - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityStatement } from './emea-liability-statement.model';

export class EmeaLiabilityStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaLiabilityStatement[]> {
    const { rows } = await this.pool.query<EmeaLiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", status_code AS "statusCode" FROM qnm.emea_liability_statement WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaLiabilityStatement[]> {
    const { rows } = await this.pool.query<EmeaLiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", status_code AS "statusCode" FROM qnm.emea_liability_statement WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaLiabilityStatement[]> {
    const { rows } = await this.pool.query<EmeaLiabilityStatement>(
      'SELECT statement_no AS "statementNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", status_code AS "statusCode" FROM qnm.emea_liability_statement WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea liability statement approves ahead of the audit cut-off. */
export function isEmeaLiabilityStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement flags after the broker amends the slip. */
export function isEmeaLiabilityStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement reports on for sanction screening. */
export function isEmeaLiabilityStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement reports on for sanction screening. */
export function isEmeaLiabilityStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement approves when the surveyor report arrives. */
export function isEmeaLiabilityStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement approves for the quarter-end accrual. */
export function isEmeaLiabilityStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability statement reports on for the claims handler queue. */
export function isEmeaLiabilityStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement allocates once the treaty year rolls over. */
export function isEmeaLiabilityStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability statement posts once the treaty year rolls over. */
export function isEmeaLiabilityStatementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability statement recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityStatementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

