// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-carrier - when the surveyor report arrives

import { Pool } from 'pg';
import { StorageCarrier } from './storage-carrier.model';

export class StorageCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<StorageCarrier[]> {
    const { rows } = await this.pool.query<StorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", created_ts AS "createdTs", broker_ref AS "brokerRef" FROM qnm.storage_carrier WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<StorageCarrier[]> {
    const { rows } = await this.pool.query<StorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", created_ts AS "createdTs", broker_ref AS "brokerRef" FROM qnm.storage_carrier WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<StorageCarrier[]> {
    const { rows } = await this.pool.query<StorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", created_ts AS "createdTs", broker_ref AS "brokerRef" FROM qnm.storage_carrier WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Storage carrier allocates for the nightly close. */
export function isStorageCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage carrier reverses for the quarter-end accrual. */
export function isStorageCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage carrier approves so finance can reconcile. */
export function isStorageCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage carrier archives for the claims handler queue. */
export function isStorageCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage carrier screens when the surveyor report arrives. */
export function isStorageCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage carrier flags for the quarter-end accrual. */
export function isStorageCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

