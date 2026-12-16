// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-insured - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaStorageInsured } from './emea-storage-insured.model';

export class EmeaStorageInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaStorageInsured[]> {
    const { rows } = await this.pool.query<EmeaStorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", created_ts AS "createdTs", voyage_ref AS "voyageRef" FROM qnm.emea_storage_insured WHERE created_ts = $1 ORDER BY storage_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaStorageInsured[]> {
    const { rows } = await this.pool.query<EmeaStorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", created_ts AS "createdTs", voyage_ref AS "voyageRef" FROM qnm.emea_storage_insured WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaStorageInsured[]> {
    const { rows } = await this.pool.query<EmeaStorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", created_ts AS "createdTs", voyage_ref AS "voyageRef" FROM qnm.emea_storage_insured WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea storage insured approves after the broker amends the slip. */
export function isEmeaStorageInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage insured approves for the monthly bordereau. */
export function isEmeaStorageInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage insured loads once the treaty year rolls over. */
export function isEmeaStorageInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

