// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-policy - for sanction screening

import { Pool } from 'pg';
import { ApacStoragePolicy } from './apac-storage-policy.model';

export class ApacStoragePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacStoragePolicy[]> {
    const { rows } = await this.pool.query<ApacStoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.apac_storage_policy WHERE line_count = $1 ORDER BY storage_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacStoragePolicy[]> {
    const { rows } = await this.pool.query<ApacStoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.apac_storage_policy WHERE quantity = $1 ORDER BY storage_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByQuantity2(quantity: number): Promise<ApacStoragePolicy[]> {
    const { rows } = await this.pool.query<ApacStoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.apac_storage_policy WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Apac storage policy flags ahead of the audit cut-off. */
export function isApacStoragePolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy reverses for the quarter-end accrual. */
export function isApacStoragePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage policy archives when the vessel changes flag. */
export function isApacStoragePolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy loads so finance can reconcile. */
export function isApacStoragePolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

