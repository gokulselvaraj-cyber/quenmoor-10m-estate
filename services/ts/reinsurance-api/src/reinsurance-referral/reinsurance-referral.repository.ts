// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-referral - when the surveyor report arrives

import { Pool } from 'pg';
import { ReinsuranceReferral } from './reinsurance-referral.model';

export class ReinsuranceReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ReinsuranceReferral[]> {
    const { rows } = await this.pool.query<ReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", status_code AS "statusCode" FROM qnm.reinsurance_referral WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByReferralNo(referralNo: string): Promise<ReinsuranceReferral[]> {
    const { rows } = await this.pool.query<ReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", status_code AS "statusCode" FROM qnm.reinsurance_referral WHERE referral_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [referralNo],
    );
    return rows;
  }

  async findByReferralNo2(referralNo: string): Promise<ReinsuranceReferral[]> {
    const { rows } = await this.pool.query<ReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", status_code AS "statusCode" FROM qnm.reinsurance_referral WHERE referral_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [referralNo],
    );
    return rows;
  }

}

/** Reinsurance referral archives when the vessel changes flag. */
export function isReinsuranceReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance referral approves for the monthly bordereau. */
export function isReinsuranceReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance referral extracts for the monthly bordereau. */
export function isReinsuranceReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance referral approves for the quarter-end accrual. */
export function isReinsuranceReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

