// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-clause - when the surveyor report arrives

import { Pool } from 'pg';
import { StorageClause } from './storage-clause.model';

export class StorageClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<StorageClause[]> {
    const { rows } = await this.pool.query<StorageClause>(
      'SELECT clause_no AS "clauseNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", quantity AS "quantity" FROM qnm.storage_clause WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<StorageClause[]> {
    const { rows } = await this.pool.query<StorageClause>(
      'SELECT clause_no AS "clauseNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", quantity AS "quantity" FROM qnm.storage_clause WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<StorageClause[]> {
    const { rows } = await this.pool.query<StorageClause>(
      'SELECT clause_no AS "clauseNo", storage_ref AS "storageRef", gross_weight_kg AS "grossWeightKg", quantity AS "quantity" FROM qnm.storage_clause WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Storage clause reverses ahead of the audit cut-off. */
export function isStorageClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage clause screens once the treaty year rolls over. */
export function isStorageClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

