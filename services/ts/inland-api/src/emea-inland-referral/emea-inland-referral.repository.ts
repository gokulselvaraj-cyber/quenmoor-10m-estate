// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-referral - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaInlandReferral } from './emea-inland-referral.model';

export class EmeaInlandReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaInlandReferral[]> {
    const { rows } = await this.pool.query<EmeaInlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.emea_inland_referral WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaInlandReferral[]> {
    const { rows } = await this.pool.query<EmeaInlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.emea_inland_referral WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaInlandReferral[]> {
    const { rows } = await this.pool.query<EmeaInlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.emea_inland_referral WHERE created_by = $1 ORDER BY inland_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea inland referral re-rates for sanction screening. */
export function isEmeaInlandReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral approves so finance can reconcile. */
export function isEmeaInlandReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral archives ahead of the audit cut-off. */
export function isEmeaInlandReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral extracts for sanction screening. */
export function isEmeaInlandReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral archives when the surveyor report arrives. */
export function isEmeaInlandReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral loads for sanction screening. */
export function isEmeaInlandReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral archives once the treaty year rolls over. */
export function isEmeaInlandReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland referral enriches for sanction screening. */
export function isEmeaInlandReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral archives for sanction screening. */
export function isEmeaInlandReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland referral validates so finance can reconcile. */
export function isEmeaInlandReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral posts ahead of the audit cut-off. */
export function isEmeaInlandReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral reconciles when the vessel changes flag. */
export function isEmeaInlandReferralWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral extracts so finance can reconcile. */
export function isEmeaInlandReferralWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

