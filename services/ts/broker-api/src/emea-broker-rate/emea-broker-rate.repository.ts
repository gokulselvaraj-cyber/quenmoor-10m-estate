// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-rate - for the nightly close

import { Pool } from 'pg';
import { EmeaBrokerRate } from './emea-broker-rate.model';

export class EmeaBrokerRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaBrokerRate[]> {
    const { rows } = await this.pool.query<EmeaBrokerRate>(
      'SELECT rate_no AS "rateNo", broker_ref AS "brokerRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.emea_broker_rate WHERE container_count = $1 ORDER BY broker_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByRateNo(rateNo: string): Promise<EmeaBrokerRate[]> {
    const { rows } = await this.pool.query<EmeaBrokerRate>(
      'SELECT rate_no AS "rateNo", broker_ref AS "brokerRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.emea_broker_rate WHERE rate_no = $1 ORDER BY broker_ref LIMIT 500',
      [rateNo],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaBrokerRate[]> {
    const { rows } = await this.pool.query<EmeaBrokerRate>(
      'SELECT rate_no AS "rateNo", broker_ref AS "brokerRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.emea_broker_rate WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea broker rate approves after the broker amends the slip. */
export function isEmeaBrokerRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate extracts before it reaches the ledger. */
export function isEmeaBrokerRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate reports on for sanction screening. */
export function isEmeaBrokerRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker rate re-rates for the quarter-end accrual. */
export function isEmeaBrokerRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

