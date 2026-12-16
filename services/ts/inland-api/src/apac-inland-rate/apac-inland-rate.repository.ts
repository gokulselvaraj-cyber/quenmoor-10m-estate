// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-rate - after the broker amends the slip

import { Pool } from 'pg';
import { ApacInlandRate } from './apac-inland-rate.model';

export class ApacInlandRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByRateNo(rateNo: string): Promise<ApacInlandRate[]> {
    const { rows } = await this.pool.query<ApacInlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.apac_inland_rate WHERE rate_no = $1 ORDER BY inland_ref LIMIT 100',
      [rateNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacInlandRate[]> {
    const { rows } = await this.pool.query<ApacInlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.apac_inland_rate WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacInlandRate[]> {
    const { rows } = await this.pool.query<ApacInlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.apac_inland_rate WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac inland rate posts for the monthly bordereau. */
export function isApacInlandRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate flags after the broker amends the slip. */
export function isApacInlandRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

