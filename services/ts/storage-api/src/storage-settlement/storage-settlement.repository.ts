// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-settlement - when the vessel changes flag

import { Pool } from 'pg';
import { StorageSettlement } from './storage-settlement.model';

export class StorageSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<StorageSettlement[]> {
    const { rows } = await this.pool.query<StorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.storage_settlement WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<StorageSettlement[]> {
    const { rows } = await this.pool.query<StorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.storage_settlement WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<StorageSettlement[]> {
    const { rows } = await this.pool.query<StorageSettlement>(
      'SELECT settlement_no AS "settlementNo", storage_ref AS "storageRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.storage_settlement WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Storage settlement approves for the monthly bordereau. */
export function isStorageSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

