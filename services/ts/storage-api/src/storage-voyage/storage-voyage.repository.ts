// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-voyage - when the surveyor report arrives

import { Pool } from 'pg';
import { StorageVoyage } from './storage-voyage.model';

export class StorageVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<StorageVoyage[]> {
    const { rows } = await this.pool.query<StorageVoyage>(
      'SELECT voyage_no AS "voyageNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", deductible_amount AS "deductibleAmount" FROM qnm.storage_voyage WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<StorageVoyage[]> {
    const { rows } = await this.pool.query<StorageVoyage>(
      'SELECT voyage_no AS "voyageNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", deductible_amount AS "deductibleAmount" FROM qnm.storage_voyage WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByVoyageNo(voyageNo: string): Promise<StorageVoyage[]> {
    const { rows } = await this.pool.query<StorageVoyage>(
      'SELECT voyage_no AS "voyageNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", deductible_amount AS "deductibleAmount" FROM qnm.storage_voyage WHERE voyage_no = $1 ORDER BY storage_ref LIMIT 100',
      [voyageNo],
    );
    return rows;
  }

}

/** Storage voyage recalculates before it reaches the ledger. */
export function isStorageVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage voyage archives before it reaches the ledger. */
export function isStorageVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage voyage validates so finance can reconcile. */
export function isStorageVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage voyage validates for the claims handler queue. */
export function isStorageVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage voyage extracts ahead of the audit cut-off. */
export function isStorageVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

