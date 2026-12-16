// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reconciliation - for the nightly close

import { Pool } from 'pg';
import { EmeaStorageReconciliation } from './emea-storage-reconciliation.model';

export class EmeaStorageReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<EmeaStorageReconciliation[]> {
    const { rows } = await this.pool.query<EmeaStorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", deductible_amount AS "deductibleAmount", status_code AS "statusCode" FROM qnm.emea_storage_reconciliation WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaStorageReconciliation[]> {
    const { rows } = await this.pool.query<EmeaStorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", deductible_amount AS "deductibleAmount", status_code AS "statusCode" FROM qnm.emea_storage_reconciliation WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaStorageReconciliation[]> {
    const { rows } = await this.pool.query<EmeaStorageReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", storage_ref AS "storageRef", deductible_amount AS "deductibleAmount", status_code AS "statusCode" FROM qnm.emea_storage_reconciliation WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea storage reconciliation validates before it reaches the ledger. */
export function isEmeaStorageReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation archives so finance can reconcile. */
export function isEmeaStorageReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation loads for sanction screening. */
export function isEmeaStorageReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

