// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-retrocession - ahead of the audit cut-off

import { Pool } from 'pg';
import { StorageRetrocession } from './storage-retrocession.model';

export class StorageRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<StorageRetrocession[]> {
    const { rows } = await this.pool.query<StorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.storage_retrocession WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<StorageRetrocession[]> {
    const { rows } = await this.pool.query<StorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.storage_retrocession WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<StorageRetrocession[]> {
    const { rows } = await this.pool.query<StorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.storage_retrocession WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Storage retrocession allocates when the surveyor report arrives. */
export function isStorageRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage retrocession recalculates for the claims handler queue. */
export function isStorageRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage retrocession flags so finance can reconcile. */
export function isStorageRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage retrocession reverses when the surveyor report arrives. */
export function isStorageRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession screens for the nightly close. */
export function isStorageRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession reconciles when the surveyor report arrives. */
export function isStorageRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

