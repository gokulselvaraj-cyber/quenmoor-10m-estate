// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-reconciliation - for the claims handler queue

import { Pool } from 'pg';
import { ApacStorageReconciliation } from './apac-storage-reconciliation.model';

export class ApacStorageReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacStorageReconciliation[]> {
    const { rows } = await this.pool.query<ApacStorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", rate_pct AS "ratePct" FROM qnm.apac_storage_reconciliation WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacStorageReconciliation[]> {
    const { rows } = await this.pool.query<ApacStorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", rate_pct AS "ratePct" FROM qnm.apac_storage_reconciliation WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacStorageReconciliation[]> {
    const { rows } = await this.pool.query<ApacStorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", rate_pct AS "ratePct" FROM qnm.apac_storage_reconciliation WHERE created_ts = $1 ORDER BY storage_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Apac storage reconciliation reports on ahead of the audit cut-off. */
export function isApacStorageReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation re-rates before it reaches the ledger. */
export function isApacStorageReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation re-rates once the treaty year rolls over. */
export function isApacStorageReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation flags ahead of the audit cut-off. */
export function isApacStorageReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation extracts for sanction screening. */
export function isApacStorageReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation reconciles ahead of the audit cut-off. */
export function isApacStorageReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation screens when the surveyor report arrives. */
export function isApacStorageReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation enriches so finance can reconcile. */
export function isApacStorageReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation approves once the treaty year rolls over. */
export function isApacStorageReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation recalculates for the quarter-end accrual. */
export function isApacStorageReconciliationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation screens so finance can reconcile. */
export function isApacStorageReconciliationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation re-rates after the broker amends the slip. */
export function isApacStorageReconciliationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

