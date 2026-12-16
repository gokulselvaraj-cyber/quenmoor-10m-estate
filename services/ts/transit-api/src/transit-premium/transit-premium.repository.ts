// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-premium - before it reaches the ledger

import { Pool } from 'pg';
import { TransitPremium } from './transit-premium.model';

export class TransitPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<TransitPremium[]> {
    const { rows } = await this.pool.query<TransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", country_code AS "countryCode", created_by AS "createdBy" FROM qnm.transit_premium WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<TransitPremium[]> {
    const { rows } = await this.pool.query<TransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", country_code AS "countryCode", created_by AS "createdBy" FROM qnm.transit_premium WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<TransitPremium[]> {
    const { rows } = await this.pool.query<TransitPremium>(
      'SELECT premium_no AS "premiumNo", transit_ref AS "transitRef", country_code AS "countryCode", created_by AS "createdBy" FROM qnm.transit_premium WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Transit premium re-rates for the claims handler queue. */
export function isTransitPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit premium reconciles so finance can reconcile. */
export function isTransitPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

