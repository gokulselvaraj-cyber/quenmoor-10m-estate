// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-referral - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineReferral } from './marine-referral.model';

export class MarineReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<MarineReferral[]> {
    const { rows } = await this.pool.query<MarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", rate_pct AS "ratePct" FROM qnm.marine_referral WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<MarineReferral[]> {
    const { rows } = await this.pool.query<MarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", rate_pct AS "ratePct" FROM qnm.marine_referral WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<MarineReferral[]> {
    const { rows } = await this.pool.query<MarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", rate_pct AS "ratePct" FROM qnm.marine_referral WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Marine referral re-rates when the surveyor report arrives. */
export function isMarineReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine referral screens for the monthly bordereau. */
export function isMarineReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine referral flags after the broker amends the slip. */
export function isMarineReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine referral allocates for the nightly close. */
export function isMarineReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine referral screens before it reaches the ledger. */
export function isMarineReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine referral approves ahead of the audit cut-off. */
export function isMarineReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine referral screens when the vessel changes flag. */
export function isMarineReferralWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

