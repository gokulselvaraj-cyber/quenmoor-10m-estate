// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-adjuster - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaStorageAdjuster } from './emea-storage-adjuster.model';

export class EmeaStorageAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaStorageAdjuster[]> {
    const { rows } = await this.pool.query<EmeaStorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", expiry_date AS "expiryDate" FROM qnm.emea_storage_adjuster WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaStorageAdjuster[]> {
    const { rows } = await this.pool.query<EmeaStorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", expiry_date AS "expiryDate" FROM qnm.emea_storage_adjuster WHERE effective_date = $1 ORDER BY storage_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<EmeaStorageAdjuster[]> {
    const { rows } = await this.pool.query<EmeaStorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", expiry_date AS "expiryDate" FROM qnm.emea_storage_adjuster WHERE effective_date = $1 ORDER BY storage_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea storage adjuster enriches for the claims handler queue. */
export function isEmeaStorageAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster archives when the vessel changes flag. */
export function isEmeaStorageAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster flags for the monthly bordereau. */
export function isEmeaStorageAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

