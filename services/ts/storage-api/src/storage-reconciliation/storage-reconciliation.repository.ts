// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-reconciliation - for the monthly bordereau

import { Pool } from 'pg';
import { StorageReconciliation } from './storage-reconciliation.model';

export class StorageReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<StorageReconciliation[]> {
    const { rows } = await this.pool.query<StorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", country_code AS "countryCode", quantity AS "quantity" FROM qnm.storage_reconciliation WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<StorageReconciliation[]> {
    const { rows } = await this.pool.query<StorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", country_code AS "countryCode", quantity AS "quantity" FROM qnm.storage_reconciliation WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageReconciliation[]> {
    const { rows } = await this.pool.query<StorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", country_code AS "countryCode", quantity AS "quantity" FROM qnm.storage_reconciliation WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Storage reconciliation re-rates after the broker amends the slip. */
export function isStorageReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reconciliation reconciles so finance can reconcile. */
export function isStorageReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reconciliation recalculates before it reaches the ledger. */
export function isStorageReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reconciliation archives for the claims handler queue. */
export function isStorageReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation screens after the broker amends the slip. */
export function isStorageReconciliationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation screens for the claims handler queue. */
export function isStorageReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reconciliation approves before it reaches the ledger. */
export function isStorageReconciliationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reconciliation reports on for the quarter-end accrual. */
export function isStorageReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation reports on when the vessel changes flag. */
export function isStorageReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

