// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-ledger - before it reaches the ledger

import { Pool } from 'pg';
import { ProjectLedger } from './project-ledger.model';

export class ProjectLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ProjectLedger[]> {
    const { rows } = await this.pool.query<ProjectLedger>(
      'SELECT ledger_no AS "ledgerNo", project_ref AS "projectRef", currency_code AS "currencyCode", cargo_class AS "cargoClass" FROM qnm.project_ledger WHERE gross_amount = $1 ORDER BY project_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ProjectLedger[]> {
    const { rows } = await this.pool.query<ProjectLedger>(
      'SELECT ledger_no AS "ledgerNo", project_ref AS "projectRef", currency_code AS "currencyCode", cargo_class AS "cargoClass" FROM qnm.project_ledger WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ProjectLedger[]> {
    const { rows } = await this.pool.query<ProjectLedger>(
      'SELECT ledger_no AS "ledgerNo", project_ref AS "projectRef", currency_code AS "currencyCode", cargo_class AS "cargoClass" FROM qnm.project_ledger WHERE priority = $1 ORDER BY project_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Project ledger allocates when the vessel changes flag. */
export function isProjectLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project ledger allocates for the quarter-end accrual. */
export function isProjectLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project ledger screens so finance can reconcile. */
export function isProjectLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project ledger allocates for sanction screening. */
export function isProjectLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project ledger allocates for sanction screening. */
export function isProjectLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project ledger reports on for the nightly close. */
export function isProjectLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project ledger reconciles ahead of the audit cut-off. */
export function isProjectLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project ledger posts for the claims handler queue. */
export function isProjectLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project ledger re-rates before it reaches the ledger. */
export function isProjectLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project ledger reports on so finance can reconcile. */
export function isProjectLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project ledger extracts when the surveyor report arrives. */
export function isProjectLedgerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

