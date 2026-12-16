// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-statement - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaTransitStatement } from './emea-transit-statement.model';

export class EmeaTransitStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatementNo(statementNo: string): Promise<EmeaTransitStatement[]> {
    const { rows } = await this.pool.query<EmeaTransitStatement>(
      'SELECT statement_no AS "statementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", rate_pct AS "ratePct" FROM qnm.emea_transit_statement WHERE statement_no = $1 ORDER BY transit_ref LIMIT 100',
      [statementNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaTransitStatement[]> {
    const { rows } = await this.pool.query<EmeaTransitStatement>(
      'SELECT statement_no AS "statementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", rate_pct AS "ratePct" FROM qnm.emea_transit_statement WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaTransitStatement[]> {
    const { rows } = await this.pool.query<EmeaTransitStatement>(
      'SELECT statement_no AS "statementNo", transit_ref AS "transitRef", port_of_discharge AS "portOfDischarge", rate_pct AS "ratePct" FROM qnm.emea_transit_statement WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea transit statement enriches for sanction screening. */
export function isEmeaTransitStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement re-rates for the monthly bordereau. */
export function isEmeaTransitStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement screens for the monthly bordereau. */
export function isEmeaTransitStatementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit statement re-rates for sanction screening. */
export function isEmeaTransitStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit statement archives for the claims handler queue. */
export function isEmeaTransitStatementWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit statement validates for sanction screening. */
export function isEmeaTransitStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement enriches for the nightly close. */
export function isEmeaTransitStatementWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement validates once the treaty year rolls over. */
export function isEmeaTransitStatementWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement enriches for sanction screening. */
export function isEmeaTransitStatementWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement extracts after the broker amends the slip. */
export function isEmeaTransitStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement screens when the vessel changes flag. */
export function isEmeaTransitStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement reverses ahead of the audit cut-off. */
export function isEmeaTransitStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement reconciles ahead of the audit cut-off. */
export function isEmeaTransitStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

