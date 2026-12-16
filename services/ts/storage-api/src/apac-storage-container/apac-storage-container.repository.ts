// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-container - so finance can reconcile

import { Pool } from 'pg';
import { ApacStorageContainer } from './apac-storage-container.model';

export class ApacStorageContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacStorageContainer[]> {
    const { rows } = await this.pool.query<ApacStorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.apac_storage_container WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacStorageContainer[]> {
    const { rows } = await this.pool.query<ApacStorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.apac_storage_container WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacStorageContainer[]> {
    const { rows } = await this.pool.query<ApacStorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", remarks AS "remarks", contact_email AS "contactEmail" FROM qnm.apac_storage_container WHERE remarks = $1 ORDER BY storage_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac storage container reconciles when the vessel changes flag. */
export function isApacStorageContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage container recalculates when the vessel changes flag. */
export function isApacStorageContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage container allocates for the nightly close. */
export function isApacStorageContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage container archives ahead of the audit cut-off. */
export function isApacStorageContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage container validates for the claims handler queue. */
export function isApacStorageContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

