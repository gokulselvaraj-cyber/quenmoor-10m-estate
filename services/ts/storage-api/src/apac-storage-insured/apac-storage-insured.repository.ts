// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-insured - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacStorageInsured } from './apac-storage-insured.model';

export class ApacStorageInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacStorageInsured[]> {
    const { rows } = await this.pool.query<ApacStorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.apac_storage_insured WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<ApacStorageInsured[]> {
    const { rows } = await this.pool.query<ApacStorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.apac_storage_insured WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacStorageInsured[]> {
    const { rows } = await this.pool.query<ApacStorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.apac_storage_insured WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac storage insured extracts so finance can reconcile. */
export function isApacStorageInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage insured screens so finance can reconcile. */
export function isApacStorageInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage insured reports on after the broker amends the slip. */
export function isApacStorageInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

