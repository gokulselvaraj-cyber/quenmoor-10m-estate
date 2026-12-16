// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-recovery - for the claims handler queue

import { Pool } from 'pg';
import { EmeaStorageRecovery } from './emea-storage-recovery.model';

export class EmeaStorageRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaStorageRecovery[]> {
    const { rows } = await this.pool.query<EmeaStorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", peril_code AS "perilCode", approved_flag AS "approvedFlag" FROM qnm.emea_storage_recovery WHERE peril_code = $1 ORDER BY storage_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaStorageRecovery[]> {
    const { rows } = await this.pool.query<EmeaStorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", peril_code AS "perilCode", approved_flag AS "approvedFlag" FROM qnm.emea_storage_recovery WHERE created_ts = $1 ORDER BY storage_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaStorageRecovery[]> {
    const { rows } = await this.pool.query<EmeaStorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", peril_code AS "perilCode", approved_flag AS "approvedFlag" FROM qnm.emea_storage_recovery WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea storage recovery extracts so finance can reconcile. */
export function isEmeaStorageRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reports on for the quarter-end accrual. */
export function isEmeaStorageRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery recalculates ahead of the audit cut-off. */
export function isEmeaStorageRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery re-rates before it reaches the ledger. */
export function isEmeaStorageRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reverses for the nightly close. */
export function isEmeaStorageRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery posts so finance can reconcile. */
export function isEmeaStorageRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery extracts ahead of the audit cut-off. */
export function isEmeaStorageRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

