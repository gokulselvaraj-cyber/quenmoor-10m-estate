// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-ledger - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaProjectLedger } from './emea-project-ledger.model';

export class EmeaProjectLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaProjectLedger[]> {
    const { rows } = await this.pool.query<EmeaProjectLedger>(
      'SELECT ledger_no AS "ledgerNo", project_ref AS "projectRef", rate_pct AS "ratePct", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_project_ledger WHERE created_by = $1 ORDER BY project_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<EmeaProjectLedger[]> {
    const { rows } = await this.pool.query<EmeaProjectLedger>(
      'SELECT ledger_no AS "ledgerNo", project_ref AS "projectRef", rate_pct AS "ratePct", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_project_ledger WHERE created_by = $1 ORDER BY project_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectLedger[]> {
    const { rows } = await this.pool.query<EmeaProjectLedger>(
      'SELECT ledger_no AS "ledgerNo", project_ref AS "projectRef", rate_pct AS "ratePct", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_project_ledger WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project ledger extracts when the vessel changes flag. */
export function isEmeaProjectLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger re-rates so finance can reconcile. */
export function isEmeaProjectLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger recalculates for the nightly close. */
export function isEmeaProjectLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger approves for the monthly bordereau. */
export function isEmeaProjectLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger reverses ahead of the audit cut-off. */
export function isEmeaProjectLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger archives after the broker amends the slip. */
export function isEmeaProjectLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger archives so finance can reconcile. */
export function isEmeaProjectLedgerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger extracts so finance can reconcile. */
export function isEmeaProjectLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger recalculates for the quarter-end accrual. */
export function isEmeaProjectLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger reports on for the claims handler queue. */
export function isEmeaProjectLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger loads when the surveyor report arrives. */
export function isEmeaProjectLedgerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

