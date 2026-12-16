// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-cancellation - ahead of the audit cut-off

import { Pool } from 'pg';
import { StorageCancellation } from './storage-cancellation.model';

export class StorageCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<StorageCancellation[]> {
    const { rows } = await this.pool.query<StorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.storage_cancellation WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageCancellation[]> {
    const { rows } = await this.pool.query<StorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.storage_cancellation WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<StorageCancellation[]> {
    const { rows } = await this.pool.query<StorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.storage_cancellation WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Storage cancellation flags when the vessel changes flag. */
export function isStorageCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

