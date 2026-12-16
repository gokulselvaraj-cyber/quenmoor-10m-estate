// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-referral - for the quarter-end accrual

import { Pool } from 'pg';
import { TransitReferral } from './transit-referral.model';

export class TransitReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<TransitReferral[]> {
    const { rows } = await this.pool.query<TransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", insured_name AS "insuredName" FROM qnm.transit_referral WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<TransitReferral[]> {
    const { rows } = await this.pool.query<TransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", insured_name AS "insuredName" FROM qnm.transit_referral WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<TransitReferral[]> {
    const { rows } = await this.pool.query<TransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", insured_name AS "insuredName" FROM qnm.transit_referral WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Transit referral screens so finance can reconcile. */
export function isTransitReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit referral screens for sanction screening. */
export function isTransitReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

