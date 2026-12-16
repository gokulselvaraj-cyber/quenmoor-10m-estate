// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-port - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaStoragePort } from './emea-storage-port.model';

export class EmeaStoragePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaStoragePort[]> {
    const { rows } = await this.pool.query<EmeaStoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_storage_port WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaStoragePort[]> {
    const { rows } = await this.pool.query<EmeaStoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_storage_port WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaStoragePort[]> {
    const { rows } = await this.pool.query<EmeaStoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_storage_port WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea storage port reconciles for sanction screening. */
export function isEmeaStoragePortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port archives for sanction screening. */
export function isEmeaStoragePortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

