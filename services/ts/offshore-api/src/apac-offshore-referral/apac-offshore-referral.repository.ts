// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-referral - for the claims handler queue

import { Pool } from 'pg';
import { ApacOffshoreReferral } from './apac-offshore-referral.model';

export class ApacOffshoreReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByReferralNo(referralNo: string): Promise<ApacOffshoreReferral[]> {
    const { rows } = await this.pool.query<ApacOffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", broker_ref AS "brokerRef" FROM qnm.apac_offshore_referral WHERE referral_no = $1 ORDER BY offshore_ref LIMIT 500',
      [referralNo],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacOffshoreReferral[]> {
    const { rows } = await this.pool.query<ApacOffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", broker_ref AS "brokerRef" FROM qnm.apac_offshore_referral WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacOffshoreReferral[]> {
    const { rows } = await this.pool.query<ApacOffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", insured_name AS "insuredName", broker_ref AS "brokerRef" FROM qnm.apac_offshore_referral WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac offshore referral posts for sanction screening. */
export function isApacOffshoreReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral archives so finance can reconcile. */
export function isApacOffshoreReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral recalculates once the treaty year rolls over. */
export function isApacOffshoreReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reconciles when the vessel changes flag. */
export function isApacOffshoreReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reconciles for sanction screening. */
export function isApacOffshoreReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral loads for the quarter-end accrual. */
export function isApacOffshoreReferralWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reports on once the treaty year rolls over. */
export function isApacOffshoreReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral posts for the claims handler queue. */
export function isApacOffshoreReferralWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

