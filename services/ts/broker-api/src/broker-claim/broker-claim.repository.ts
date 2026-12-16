// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-claim - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerClaim } from './broker-claim.model';

export class BrokerClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByClaimNo(claimNo: string): Promise<BrokerClaim[]> {
    const { rows } = await this.pool.query<BrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", status_code AS "statusCode", sum_insured AS "sumInsured" FROM qnm.broker_claim WHERE claim_no = $1 ORDER BY broker_ref LIMIT 500',
      [claimNo],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<BrokerClaim[]> {
    const { rows } = await this.pool.query<BrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", status_code AS "statusCode", sum_insured AS "sumInsured" FROM qnm.broker_claim WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<BrokerClaim[]> {
    const { rows } = await this.pool.query<BrokerClaim>(
      'SELECT claim_no AS "claimNo", broker_ref AS "brokerRef", status_code AS "statusCode", sum_insured AS "sumInsured" FROM qnm.broker_claim WHERE currency_code = $1 ORDER BY broker_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Broker claim loads for the monthly bordereau. */
export function isBrokerClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker claim validates once the treaty year rolls over. */
export function isBrokerClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim allocates when the vessel changes flag. */
export function isBrokerClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker claim enriches for the quarter-end accrual. */
export function isBrokerClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker claim screens so finance can reconcile. */
export function isBrokerClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker claim flags once the treaty year rolls over. */
export function isBrokerClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

