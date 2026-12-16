// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-hold - for sanction screening

import { Pool } from 'pg';
import { ApacMarineHold } from './apac-marine-hold.model';

export class ApacMarineHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacMarineHold[]> {
    const { rows } = await this.pool.query<ApacMarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", gross_weight_kg AS "grossWeightKg", effective_date AS "effectiveDate" FROM qnm.apac_marine_hold WHERE country_code = $1 ORDER BY marine_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacMarineHold[]> {
    const { rows } = await this.pool.query<ApacMarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", gross_weight_kg AS "grossWeightKg", effective_date AS "effectiveDate" FROM qnm.apac_marine_hold WHERE status_code = $1 ORDER BY marine_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacMarineHold[]> {
    const { rows } = await this.pool.query<ApacMarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", gross_weight_kg AS "grossWeightKg", effective_date AS "effectiveDate" FROM qnm.apac_marine_hold WHERE net_amount = $1 ORDER BY marine_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Apac marine hold enriches when the vessel changes flag. */
export function isApacMarineHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine hold validates for the claims handler queue. */
export function isApacMarineHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine hold validates for the quarter-end accrual. */
export function isApacMarineHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

