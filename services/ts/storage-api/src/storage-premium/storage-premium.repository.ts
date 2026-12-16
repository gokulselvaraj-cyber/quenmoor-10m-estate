// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-premium - for the claims handler queue

import { Pool } from 'pg';
import { StoragePremium } from './storage-premium.model';

export class StoragePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<StoragePremium[]> {
    const { rows } = await this.pool.query<StoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", remarks AS "remarks", quantity AS "quantity" FROM qnm.storage_premium WHERE currency_code = $1 ORDER BY storage_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<StoragePremium[]> {
    const { rows } = await this.pool.query<StoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", remarks AS "remarks", quantity AS "quantity" FROM qnm.storage_premium WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<StoragePremium[]> {
    const { rows } = await this.pool.query<StoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", remarks AS "remarks", quantity AS "quantity" FROM qnm.storage_premium WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Storage premium allocates when the vessel changes flag. */
export function isStoragePremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

