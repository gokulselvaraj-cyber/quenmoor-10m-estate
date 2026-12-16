// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-referral - for the quarter-end accrual

import { Pool } from 'pg';
import { LiabilityReferral } from './liability-referral.model';

export class LiabilityReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<LiabilityReferral[]> {
    const { rows } = await this.pool.query<LiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.liability_referral WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByReferralNo(referralNo: string): Promise<LiabilityReferral[]> {
    const { rows } = await this.pool.query<LiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.liability_referral WHERE referral_no = $1 ORDER BY liability_ref LIMIT 500',
      [referralNo],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<LiabilityReferral[]> {
    const { rows } = await this.pool.query<LiabilityReferral>(
      'SELECT referral_no AS "referralNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.liability_referral WHERE line_count = $1 ORDER BY liability_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Liability referral validates ahead of the audit cut-off. */
export function isLiabilityReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral reverses before it reaches the ledger. */
export function isLiabilityReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral reconciles once the treaty year rolls over. */
export function isLiabilityReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability referral archives for the claims handler queue. */
export function isLiabilityReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability referral allocates after the broker amends the slip. */
export function isLiabilityReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral reports on when the vessel changes flag. */
export function isLiabilityReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral archives for the nightly close. */
export function isLiabilityReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral enriches for the claims handler queue. */
export function isLiabilityReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral extracts for the nightly close. */
export function isLiabilityReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral re-rates when the surveyor report arrives. */
export function isLiabilityReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral approves when the surveyor report arrives. */
export function isLiabilityReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral extracts for the monthly bordereau. */
export function isLiabilityReferralWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

