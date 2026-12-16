// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-referral - for the nightly close

import { Pool } from 'pg';
import { ApacTransitReferral } from './apac-transit-referral.model';

export class ApacTransitReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacTransitReferral[]> {
    const { rows } = await this.pool.query<ApacTransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_transit_referral WHERE line_count = $1 ORDER BY transit_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacTransitReferral[]> {
    const { rows } = await this.pool.query<ApacTransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_transit_referral WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByExpiryDate2(expiryDate: string): Promise<ApacTransitReferral[]> {
    const { rows } = await this.pool.query<ApacTransitReferral>(
      'SELECT referral_no AS "referralNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", gross_amount AS "grossAmount" FROM qnm.apac_transit_referral WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac transit referral allocates when the vessel changes flag. */
export function isApacTransitReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit referral extracts so finance can reconcile. */
export function isApacTransitReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit referral re-rates ahead of the audit cut-off. */
export function isApacTransitReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit referral allocates once the treaty year rolls over. */
export function isApacTransitReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit referral reconciles ahead of the audit cut-off. */
export function isApacTransitReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit referral screens ahead of the audit cut-off. */
export function isApacTransitReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit referral loads for the nightly close. */
export function isApacTransitReferralWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit referral reconciles ahead of the audit cut-off. */
export function isApacTransitReferralWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit referral reports on for the claims handler queue. */
export function isApacTransitReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

