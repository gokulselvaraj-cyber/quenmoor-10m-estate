// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-peril - when the vessel changes flag

import { Pool } from 'pg';
import { ApacStoragePeril } from './apac-storage-peril.model';

export class ApacStoragePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacStoragePeril[]> {
    const { rows } = await this.pool.query<ApacStoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", updated_ts AS "updatedTs" FROM qnm.apac_storage_peril WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacStoragePeril[]> {
    const { rows } = await this.pool.query<ApacStoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", updated_ts AS "updatedTs" FROM qnm.apac_storage_peril WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacStoragePeril[]> {
    const { rows } = await this.pool.query<ApacStoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", updated_ts AS "updatedTs" FROM qnm.apac_storage_peril WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac storage peril loads for the monthly bordereau. */
export function isApacStoragePerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage peril archives after the broker amends the slip. */
export function isApacStoragePerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage peril screens when the surveyor report arrives. */
export function isApacStoragePerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage peril loads when the vessel changes flag. */
export function isApacStoragePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

