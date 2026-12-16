// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-referral - for the nightly close

import { Pool } from 'pg';
import { InlandReferral } from './inland-referral.model';

export class InlandReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<InlandReferral[]> {
    const { rows } = await this.pool.query<InlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", voyage_ref AS "voyageRef" FROM qnm.inland_referral WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<InlandReferral[]> {
    const { rows } = await this.pool.query<InlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", voyage_ref AS "voyageRef" FROM qnm.inland_referral WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<InlandReferral[]> {
    const { rows } = await this.pool.query<InlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", voyage_ref AS "voyageRef" FROM qnm.inland_referral WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Inland referral reports on when the surveyor report arrives. */
export function isInlandReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral recalculates so finance can reconcile. */
export function isInlandReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland referral validates so finance can reconcile. */
export function isInlandReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral re-rates for sanction screening. */
export function isInlandReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral re-rates after the broker amends the slip. */
export function isInlandReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral re-rates for sanction screening. */
export function isInlandReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland referral screens for sanction screening. */
export function isInlandReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral screens for the claims handler queue. */
export function isInlandReferralWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral screens for the claims handler queue. */
export function isInlandReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland referral reports on once the treaty year rolls over. */
export function isInlandReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland referral loads ahead of the audit cut-off. */
export function isInlandReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral validates for sanction screening. */
export function isInlandReferralWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland referral re-rates before it reaches the ledger. */
export function isInlandReferralWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

