// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-currency - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacReinsuranceCurrency } from './apac-reinsurance-currency.model';

export class ApacReinsuranceCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<ApacReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_currency WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_currency WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_currency WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac reinsurance currency enriches before it reaches the ledger. */
export function isApacReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency reconciles for the nightly close. */
export function isApacReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency reconciles once the treaty year rolls over. */
export function isApacReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency re-rates before it reaches the ledger. */
export function isApacReinsuranceCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

