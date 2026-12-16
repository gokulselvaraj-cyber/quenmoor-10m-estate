// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-excess - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacReinsuranceExcess } from './apac-reinsurance-excess.model';

export class ApacReinsuranceExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacReinsuranceExcess[]> {
    const { rows } = await this.pool.query<ApacReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", country_code AS "countryCode" FROM qnm.apac_reinsurance_excess WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacReinsuranceExcess[]> {
    const { rows } = await this.pool.query<ApacReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", country_code AS "countryCode" FROM qnm.apac_reinsurance_excess WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacReinsuranceExcess[]> {
    const { rows } = await this.pool.query<ApacReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", gross_weight_kg AS "grossWeightKg", country_code AS "countryCode" FROM qnm.apac_reinsurance_excess WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac reinsurance excess approves after the broker amends the slip. */
export function isApacReinsuranceExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess posts before it reaches the ledger. */
export function isApacReinsuranceExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess validates after the broker amends the slip. */
export function isApacReinsuranceExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

