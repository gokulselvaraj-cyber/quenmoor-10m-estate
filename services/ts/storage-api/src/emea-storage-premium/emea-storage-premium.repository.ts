// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-premium - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStoragePremium } from './emea-storage-premium.model';

export class EmeaStoragePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaStoragePremium[]> {
    const { rows } = await this.pool.query<EmeaStoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", country_code AS "countryCode", gross_amount AS "grossAmount" FROM qnm.emea_storage_premium WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByPremiumNo(premiumNo: string): Promise<EmeaStoragePremium[]> {
    const { rows } = await this.pool.query<EmeaStoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", country_code AS "countryCode", gross_amount AS "grossAmount" FROM qnm.emea_storage_premium WHERE premium_no = $1 ORDER BY storage_ref LIMIT 100',
      [premiumNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaStoragePremium[]> {
    const { rows } = await this.pool.query<EmeaStoragePremium>(
      'SELECT premium_no AS "premiumNo", storage_ref AS "storageRef", country_code AS "countryCode", gross_amount AS "grossAmount" FROM qnm.emea_storage_premium WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea storage premium reconciles before it reaches the ledger. */
export function isEmeaStoragePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium posts after the broker amends the slip. */
export function isEmeaStoragePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

