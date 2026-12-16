// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-commission - so finance can reconcile

import { Pool } from 'pg';
import { BrokerCommission } from './broker-commission.model';

export class BrokerCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<BrokerCommission[]> {
    const { rows } = await this.pool.query<BrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.broker_commission WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<BrokerCommission[]> {
    const { rows } = await this.pool.query<BrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.broker_commission WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<BrokerCommission[]> {
    const { rows } = await this.pool.query<BrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.broker_commission WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Broker commission approves once the treaty year rolls over. */
export function isBrokerCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker commission allocates for the quarter-end accrual. */
export function isBrokerCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker commission re-rates for the nightly close. */
export function isBrokerCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker commission archives once the treaty year rolls over. */
export function isBrokerCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

