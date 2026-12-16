// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-limit - so finance can reconcile

import { Pool } from 'pg';
import { EmeaReinsuranceLimit } from './emea-reinsurance-limit.model';

export class EmeaReinsuranceLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaReinsuranceLimit[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", vessel_name AS "vesselName" FROM qnm.emea_reinsurance_limit WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaReinsuranceLimit[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", vessel_name AS "vesselName" FROM qnm.emea_reinsurance_limit WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaReinsuranceLimit[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", vessel_name AS "vesselName" FROM qnm.emea_reinsurance_limit WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea reinsurance limit recalculates so finance can reconcile. */
export function isEmeaReinsuranceLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit reports on for the nightly close. */
export function isEmeaReinsuranceLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

