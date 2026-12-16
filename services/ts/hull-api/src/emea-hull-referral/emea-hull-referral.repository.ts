// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-referral - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaHullReferral } from './emea-hull-referral.model';

export class EmeaHullReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaHullReferral[]> {
    const { rows } = await this.pool.query<EmeaHullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.emea_hull_referral WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaHullReferral[]> {
    const { rows } = await this.pool.query<EmeaHullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.emea_hull_referral WHERE container_count = $1 ORDER BY hull_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<EmeaHullReferral[]> {
    const { rows } = await this.pool.query<EmeaHullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", gross_amount AS "grossAmount" FROM qnm.emea_hull_referral WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea hull referral approves when the surveyor report arrives. */
export function isEmeaHullReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral loads for the monthly bordereau. */
export function isEmeaHullReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral enriches for the monthly bordereau. */
export function isEmeaHullReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral recalculates before it reaches the ledger. */
export function isEmeaHullReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull referral flags for the claims handler queue. */
export function isEmeaHullReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral reverses when the vessel changes flag. */
export function isEmeaHullReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

