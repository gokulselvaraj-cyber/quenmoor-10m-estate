// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-recovery - once the treaty year rolls over

import { Pool } from 'pg';
import { StorageRecovery } from './storage-recovery.model';

export class StorageRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<StorageRecovery[]> {
    const { rows } = await this.pool.query<StorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", gross_amount AS "grossAmount" FROM qnm.storage_recovery WHERE effective_date = $1 ORDER BY storage_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<StorageRecovery[]> {
    const { rows } = await this.pool.query<StorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", gross_amount AS "grossAmount" FROM qnm.storage_recovery WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<StorageRecovery[]> {
    const { rows } = await this.pool.query<StorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", gross_amount AS "grossAmount" FROM qnm.storage_recovery WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Storage recovery posts for the nightly close. */
export function isStorageRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage recovery reverses when the vessel changes flag. */
export function isStorageRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage recovery allocates for the quarter-end accrual. */
export function isStorageRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

