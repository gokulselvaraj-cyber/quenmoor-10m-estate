// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-premium - after the broker amends the slip

import { Pool } from 'pg';
import { OffshorePremium } from './offshore-premium.model';

export class OffshorePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<OffshorePremium[]> {
    const { rows } = await this.pool.query<OffshorePremium>(
      'SELECT premium_no AS "premiumNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.offshore_premium WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshorePremium[]> {
    const { rows } = await this.pool.query<OffshorePremium>(
      'SELECT premium_no AS "premiumNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.offshore_premium WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<OffshorePremium[]> {
    const { rows } = await this.pool.query<OffshorePremium>(
      'SELECT premium_no AS "premiumNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", contact_email AS "contactEmail" FROM qnm.offshore_premium WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Offshore premium enriches for sanction screening. */
export function isOffshorePremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium archives once the treaty year rolls over. */
export function isOffshorePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

