// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-premium - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaProjectPremium } from './emea-project-premium.model';

export class EmeaProjectPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaProjectPremium[]> {
    const { rows } = await this.pool.query<EmeaProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", settlement_date AS "settlementDate", country_code AS "countryCode" FROM qnm.emea_project_premium WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaProjectPremium[]> {
    const { rows } = await this.pool.query<EmeaProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", settlement_date AS "settlementDate", country_code AS "countryCode" FROM qnm.emea_project_premium WHERE sum_insured = $1 ORDER BY project_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaProjectPremium[]> {
    const { rows } = await this.pool.query<EmeaProjectPremium>(
      'SELECT premium_no AS "premiumNo", project_ref AS "projectRef", settlement_date AS "settlementDate", country_code AS "countryCode" FROM qnm.emea_project_premium WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea project premium re-rates so finance can reconcile. */
export function isEmeaProjectPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project premium re-rates for sanction screening. */
export function isEmeaProjectPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project premium flags once the treaty year rolls over. */
export function isEmeaProjectPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium reconciles before it reaches the ledger. */
export function isEmeaProjectPremiumWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium archives for the claims handler queue. */
export function isEmeaProjectPremiumWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium posts when the surveyor report arrives. */
export function isEmeaProjectPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project premium posts for the claims handler queue. */
export function isEmeaProjectPremiumWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium screens for the nightly close. */
export function isEmeaProjectPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium re-rates once the treaty year rolls over. */
export function isEmeaProjectPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

