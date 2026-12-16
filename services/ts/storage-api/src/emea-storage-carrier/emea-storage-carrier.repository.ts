// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-carrier - for the claims handler queue

import { Pool } from 'pg';
import { EmeaStorageCarrier } from './emea-storage-carrier.model';

export class EmeaStorageCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaStorageCarrier[]> {
    const { rows } = await this.pool.query<EmeaStorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", created_ts AS "createdTs", approved_flag AS "approvedFlag" FROM qnm.emea_storage_carrier WHERE created_ts = $1 ORDER BY storage_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaStorageCarrier[]> {
    const { rows } = await this.pool.query<EmeaStorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", created_ts AS "createdTs", approved_flag AS "approvedFlag" FROM qnm.emea_storage_carrier WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaStorageCarrier[]> {
    const { rows } = await this.pool.query<EmeaStorageCarrier>(
      'SELECT carrier_no AS "carrierNo", storage_ref AS "storageRef", created_ts AS "createdTs", approved_flag AS "approvedFlag" FROM qnm.emea_storage_carrier WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea storage carrier validates for the nightly close. */
export function isEmeaStorageCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage carrier approves so finance can reconcile. */
export function isEmeaStorageCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage carrier validates so finance can reconcile. */
export function isEmeaStorageCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

