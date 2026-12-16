// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-accumulation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaStorageAccumulation } from './emea-storage-accumulation.model';

export class EmeaStorageAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaStorageAccumulation[]> {
    const { rows } = await this.pool.query<EmeaStorageAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", storage_ref AS "storageRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_storage_accumulation WHERE currency_code = $1 ORDER BY storage_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaStorageAccumulation[]> {
    const { rows } = await this.pool.query<EmeaStorageAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", storage_ref AS "storageRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_storage_accumulation WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<EmeaStorageAccumulation[]> {
    const { rows } = await this.pool.query<EmeaStorageAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", storage_ref AS "storageRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_storage_accumulation WHERE currency_code = $1 ORDER BY storage_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea storage accumulation loads after the broker amends the slip. */
export function isEmeaStorageAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation archives before it reaches the ledger. */
export function isEmeaStorageAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

