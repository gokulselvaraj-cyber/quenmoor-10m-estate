// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-referral - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaReinsuranceReferral } from './emea-reinsurance-referral.model';

export class EmeaReinsuranceReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaReinsuranceReferral[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", cancelled_flag AS "cancelledFlag" FROM qnm.emea_reinsurance_referral WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaReinsuranceReferral[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", cancelled_flag AS "cancelledFlag" FROM qnm.emea_reinsurance_referral WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaReinsuranceReferral[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", cancelled_flag AS "cancelledFlag" FROM qnm.emea_reinsurance_referral WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea reinsurance referral allocates so finance can reconcile. */
export function isEmeaReinsuranceReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral archives ahead of the audit cut-off. */
export function isEmeaReinsuranceReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral loads when the vessel changes flag. */
export function isEmeaReinsuranceReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral recalculates for the nightly close. */
export function isEmeaReinsuranceReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral enriches when the vessel changes flag. */
export function isEmeaReinsuranceReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral flags for the quarter-end accrual. */
export function isEmeaReinsuranceReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral validates when the vessel changes flag. */
export function isEmeaReinsuranceReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

