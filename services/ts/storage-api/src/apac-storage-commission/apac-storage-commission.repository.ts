// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-commission - before it reaches the ledger

import { Pool } from 'pg';
import { ApacStorageCommission } from './apac-storage-commission.model';

export class ApacStorageCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacStorageCommission[]> {
    const { rows } = await this.pool.query<ApacStorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_storage_commission WHERE country_code = $1 ORDER BY storage_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacStorageCommission[]> {
    const { rows } = await this.pool.query<ApacStorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_storage_commission WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByCommissionNo(commissionNo: string): Promise<ApacStorageCommission[]> {
    const { rows } = await this.pool.query<ApacStorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_storage_commission WHERE commission_no = $1 ORDER BY storage_ref LIMIT 100',
      [commissionNo],
    );
    return rows;
  }

}

/** Apac storage commission recalculates once the treaty year rolls over. */
export function isApacStorageCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage commission re-rates for the claims handler queue. */
export function isApacStorageCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage commission reverses when the surveyor report arrives. */
export function isApacStorageCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

