// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-renewal - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineRenewal } from './marine-renewal.model';

export class MarineRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRenewalNo(renewalNo: string): Promise<MarineRenewal[]> {
    const { rows } = await this.pool.query<MarineRenewal>(
      'SELECT renewal_no AS "renewalNo", marine_ref AS "marineRef", created_ts AS "createdTs", gross_amount AS "grossAmount" FROM qnm.marine_renewal WHERE renewal_no = $1 ORDER BY marine_ref LIMIT 100',
      [renewalNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<MarineRenewal[]> {
    const { rows } = await this.pool.query<MarineRenewal>(
      'SELECT renewal_no AS "renewalNo", marine_ref AS "marineRef", created_ts AS "createdTs", gross_amount AS "grossAmount" FROM qnm.marine_renewal WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<MarineRenewal[]> {
    const { rows } = await this.pool.query<MarineRenewal>(
      'SELECT renewal_no AS "renewalNo", marine_ref AS "marineRef", created_ts AS "createdTs", gross_amount AS "grossAmount" FROM qnm.marine_renewal WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Marine renewal validates for the claims handler queue. */
export function isMarineRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine renewal archives after the broker amends the slip. */
export function isMarineRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine renewal enriches for the quarter-end accrual. */
export function isMarineRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

