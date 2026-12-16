// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-premium - after the broker amends the slip

import { Pool } from 'pg';
import { ApacMarinePremium } from './apac-marine-premium.model';

export class ApacMarinePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacMarinePremium[]> {
    const { rows } = await this.pool.query<ApacMarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.apac_marine_premium WHERE country_code = $1 ORDER BY marine_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacMarinePremium[]> {
    const { rows } = await this.pool.query<ApacMarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.apac_marine_premium WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacMarinePremium[]> {
    const { rows } = await this.pool.query<ApacMarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.apac_marine_premium WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac marine premium reports on for the quarter-end accrual. */
export function isApacMarinePremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium loads for sanction screening. */
export function isApacMarinePremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium approves for the monthly bordereau. */
export function isApacMarinePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium flags for the monthly bordereau. */
export function isApacMarinePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium posts for the monthly bordereau. */
export function isApacMarinePremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium screens once the treaty year rolls over. */
export function isApacMarinePremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium reports on for the monthly bordereau. */
export function isApacMarinePremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium re-rates when the vessel changes flag. */
export function isApacMarinePremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

