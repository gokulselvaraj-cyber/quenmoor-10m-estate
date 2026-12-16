// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-referral - before it reaches the ledger

import { Pool } from 'pg';
import { OffshoreReferral } from './offshore-referral.model';

export class OffshoreReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<OffshoreReferral[]> {
    const { rows } = await this.pool.query<OffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", gross_weight_kg AS "grossWeightKg", reserve_amount AS "reserveAmount" FROM qnm.offshore_referral WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<OffshoreReferral[]> {
    const { rows } = await this.pool.query<OffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", gross_weight_kg AS "grossWeightKg", reserve_amount AS "reserveAmount" FROM qnm.offshore_referral WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<OffshoreReferral[]> {
    const { rows } = await this.pool.query<OffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", gross_weight_kg AS "grossWeightKg", reserve_amount AS "reserveAmount" FROM qnm.offshore_referral WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Offshore referral enriches for sanction screening. */
export function isOffshoreReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral enriches for the claims handler queue. */
export function isOffshoreReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore referral re-rates for the nightly close. */
export function isOffshoreReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral loads so finance can reconcile. */
export function isOffshoreReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral allocates when the vessel changes flag. */
export function isOffshoreReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral approves after the broker amends the slip. */
export function isOffshoreReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral archives once the treaty year rolls over. */
export function isOffshoreReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

