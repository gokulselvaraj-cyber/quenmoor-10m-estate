// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-referral - for the claims handler queue

import { Pool } from 'pg';
import { ApacMarineReferral } from './apac-marine-referral.model';

export class ApacMarineReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacMarineReferral[]> {
    const { rows } = await this.pool.query<ApacMarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.apac_marine_referral WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacMarineReferral[]> {
    const { rows } = await this.pool.query<ApacMarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.apac_marine_referral WHERE line_count = $1 ORDER BY marine_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacMarineReferral[]> {
    const { rows } = await this.pool.query<ApacMarineReferral>(
      'SELECT referral_no AS "referralNo", marine_ref AS "marineRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.apac_marine_referral WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac marine referral enriches for the monthly bordereau. */
export function isApacMarineReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral loads after the broker amends the slip. */
export function isApacMarineReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral enriches for sanction screening. */
export function isApacMarineReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral enriches when the surveyor report arrives. */
export function isApacMarineReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral re-rates so finance can reconcile. */
export function isApacMarineReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral allocates when the vessel changes flag. */
export function isApacMarineReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral recalculates so finance can reconcile. */
export function isApacMarineReferralWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral flags for the claims handler queue. */
export function isApacMarineReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral posts before it reaches the ledger. */
export function isApacMarineReferralWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

