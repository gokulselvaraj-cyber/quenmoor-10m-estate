// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-limit - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacBrokerLimit } from './apac-broker-limit.model';

export class ApacBrokerLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacBrokerLimit[]> {
    const { rows } = await this.pool.query<ApacBrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", remarks AS "remarks" FROM qnm.apac_broker_limit WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacBrokerLimit[]> {
    const { rows } = await this.pool.query<ApacBrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", remarks AS "remarks" FROM qnm.apac_broker_limit WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<ApacBrokerLimit[]> {
    const { rows } = await this.pool.query<ApacBrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", remarks AS "remarks" FROM qnm.apac_broker_limit WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac broker limit flags for the monthly bordereau. */
export function isApacBrokerLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker limit re-rates for sanction screening. */
export function isApacBrokerLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

