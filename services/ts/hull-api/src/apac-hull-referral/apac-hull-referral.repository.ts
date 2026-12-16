// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-referral - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacHullReferral } from './apac-hull-referral.model';

export class ApacHullReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ApacHullReferral[]> {
    const { rows } = await this.pool.query<ApacHullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", contact_email AS "contactEmail", country_code AS "countryCode" FROM qnm.apac_hull_referral WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacHullReferral[]> {
    const { rows } = await this.pool.query<ApacHullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", contact_email AS "contactEmail", country_code AS "countryCode" FROM qnm.apac_hull_referral WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacHullReferral[]> {
    const { rows } = await this.pool.query<ApacHullReferral>(
      'SELECT referral_no AS "referralNo", hull_ref AS "hullRef", contact_email AS "contactEmail", country_code AS "countryCode" FROM qnm.apac_hull_referral WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac hull referral enriches before it reaches the ledger. */
export function isApacHullReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull referral validates for the monthly bordereau. */
export function isApacHullReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull referral enriches for the quarter-end accrual. */
export function isApacHullReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull referral reverses when the surveyor report arrives. */
export function isApacHullReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull referral re-rates for the monthly bordereau. */
export function isApacHullReferralWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull referral validates once the treaty year rolls over. */
export function isApacHullReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull referral loads for the quarter-end accrual. */
export function isApacHullReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull referral posts so finance can reconcile. */
export function isApacHullReferralWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull referral reverses once the treaty year rolls over. */
export function isApacHullReferralWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

