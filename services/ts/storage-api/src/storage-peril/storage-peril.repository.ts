// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-peril - for the quarter-end accrual

import { Pool } from 'pg';
import { StoragePeril } from './storage-peril.model';

export class StoragePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<StoragePeril[]> {
    const { rows } = await this.pool.query<StoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", net_amount AS "netAmount", tax_amount AS "taxAmount" FROM qnm.storage_peril WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<StoragePeril[]> {
    const { rows } = await this.pool.query<StoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", net_amount AS "netAmount", tax_amount AS "taxAmount" FROM qnm.storage_peril WHERE net_amount = $1 ORDER BY storage_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<StoragePeril[]> {
    const { rows } = await this.pool.query<StoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", net_amount AS "netAmount", tax_amount AS "taxAmount" FROM qnm.storage_peril WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Storage peril validates when the vessel changes flag. */
export function isStoragePerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage peril approves for the claims handler queue. */
export function isStoragePerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage peril re-rates so finance can reconcile. */
export function isStoragePerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage peril archives for the monthly bordereau. */
export function isStoragePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage peril reverses for the claims handler queue. */
export function isStoragePerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage peril extracts for the nightly close. */
export function isStoragePerilWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

