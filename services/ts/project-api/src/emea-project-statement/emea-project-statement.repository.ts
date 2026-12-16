// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaProjectStatement } from './emea-project-statement.model';

export class EmeaProjectStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaProjectStatement[]> {
    const { rows } = await this.pool.query<EmeaProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.emea_project_statement WHERE quantity = $1 ORDER BY project_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaProjectStatement[]> {
    const { rows } = await this.pool.query<EmeaProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.emea_project_statement WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaProjectStatement[]> {
    const { rows } = await this.pool.query<EmeaProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.emea_project_statement WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea project statement approves so finance can reconcile. */
export function isEmeaProjectStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement re-rates for the quarter-end accrual. */
export function isEmeaProjectStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project statement re-rates ahead of the audit cut-off. */
export function isEmeaProjectStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement loads when the surveyor report arrives. */
export function isEmeaProjectStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement loads after the broker amends the slip. */
export function isEmeaProjectStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project statement allocates when the vessel changes flag. */
export function isEmeaProjectStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project statement archives for the monthly bordereau. */
export function isEmeaProjectStatementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project statement extracts when the vessel changes flag. */
export function isEmeaProjectStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

