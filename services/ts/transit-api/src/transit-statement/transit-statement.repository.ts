// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitStatement } from './transit-statement.model';

export class TransitStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<TransitStatement[]> {
    const { rows } = await this.pool.query<TransitStatement>(
      'SELECT statement_no AS "statementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", country_code AS "countryCode" FROM qnm.transit_statement WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<TransitStatement[]> {
    const { rows } = await this.pool.query<TransitStatement>(
      'SELECT statement_no AS "statementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", country_code AS "countryCode" FROM qnm.transit_statement WHERE peril_code = $1 ORDER BY transit_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<TransitStatement[]> {
    const { rows } = await this.pool.query<TransitStatement>(
      'SELECT statement_no AS "statementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", country_code AS "countryCode" FROM qnm.transit_statement WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Transit statement archives after the broker amends the slip. */
export function isTransitStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement loads when the vessel changes flag. */
export function isTransitStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement posts for the quarter-end accrual. */
export function isTransitStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement reconciles before it reaches the ledger. */
export function isTransitStatementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement reports on for the nightly close. */
export function isTransitStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

