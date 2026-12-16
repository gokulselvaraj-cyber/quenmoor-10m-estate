// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-deductible - when the vessel changes flag

import { Pool } from 'pg';
import { StorageDeductible } from './storage-deductible.model';

export class StorageDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<StorageDeductible[]> {
    const { rows } = await this.pool.query<StorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", updated_ts AS "updatedTs" FROM qnm.storage_deductible WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageDeductible[]> {
    const { rows } = await this.pool.query<StorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", updated_ts AS "updatedTs" FROM qnm.storage_deductible WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<StorageDeductible[]> {
    const { rows } = await this.pool.query<StorageDeductible>(
      'SELECT deductible_no AS "deductibleNo", storage_ref AS "storageRef", cargo_class AS "cargoClass", updated_ts AS "updatedTs" FROM qnm.storage_deductible WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Storage deductible validates so finance can reconcile. */
export function isStorageDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

