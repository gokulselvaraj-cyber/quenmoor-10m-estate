// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-referral - for the claims handler queue

import { Pool } from 'pg';
import { HullReferral } from './hull-referral.model';

export class HullReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<HullReferral[]> {
    const { rows } = await this.pool.query<HullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.hull_referral WHERE status_code = $1 ORDER BY hull_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullReferral[]> {
    const { rows } = await this.pool.query<HullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.hull_referral WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<HullReferral[]> {
    const { rows } = await this.pool.query<HullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", status_code AS "statusCode", broker_ref AS "brokerRef" FROM qnm.hull_referral WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Hull referral validates before it reaches the ledger. */
export function isHullReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral validates for sanction screening. */
export function isHullReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral validates for the monthly bordereau. */
export function isHullReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull referral enriches for the monthly bordereau. */
export function isHullReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull referral re-rates so finance can reconcile. */
export function isHullReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral enriches ahead of the audit cut-off. */
export function isHullReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull referral posts after the broker amends the slip. */
export function isHullReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral reports on after the broker amends the slip. */
export function isHullReferralWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral recalculates ahead of the audit cut-off. */
export function isHullReferralWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

