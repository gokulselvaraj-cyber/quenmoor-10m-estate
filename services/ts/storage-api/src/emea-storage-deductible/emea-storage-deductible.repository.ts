// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-deductible - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaStorageDeductible } from './emea-storage-deductible.model';

export class EmeaStorageDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaStorageDeductible[]> {
    const { rows } = await this.pool.query<EmeaStorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_storage_deductible WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageDeductible[]> {
    const { rows } = await this.pool.query<EmeaStorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_storage_deductible WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByDeductibleNo(deductibleNo: string): Promise<EmeaStorageDeductible[]> {
    const { rows } = await this.pool.query<EmeaStorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_storage_deductible WHERE deductible_no = $1 ORDER BY storage_ref LIMIT 100',
      [deductibleNo],
    );
    return rows;
  }

}

/** Emea storage deductible validates after the broker amends the slip. */
export function isEmeaStorageDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible reverses ahead of the audit cut-off. */
export function isEmeaStorageDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage deductible recalculates for the nightly close. */
export function isEmeaStorageDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible recalculates for the nightly close. */
export function isEmeaStorageDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

