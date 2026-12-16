// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-premium - ahead of the audit cut-off

import { Pool } from 'pg';
import { ReinsurancePremium } from './reinsurance-premium.model';

export class ReinsurancePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ReinsurancePremium[]> {
    const { rows } = await this.pool.query<ReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", effective_date AS "effectiveDate" FROM qnm.reinsurance_premium WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsurancePremium[]> {
    const { rows } = await this.pool.query<ReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", effective_date AS "effectiveDate" FROM qnm.reinsurance_premium WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ReinsurancePremium[]> {
    const { rows } = await this.pool.query<ReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", effective_date AS "effectiveDate" FROM qnm.reinsurance_premium WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Reinsurance premium extracts for the nightly close. */
export function isReinsurancePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance premium re-rates when the surveyor report arrives. */
export function isReinsurancePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium validates so finance can reconcile. */
export function isReinsurancePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance premium approves for the quarter-end accrual. */
export function isReinsurancePremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium posts when the vessel changes flag. */
export function isReinsurancePremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance premium enriches once the treaty year rolls over. */
export function isReinsurancePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium reconciles before it reaches the ledger. */
export function isReinsurancePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance premium approves for sanction screening. */
export function isReinsurancePremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance premium archives after the broker amends the slip. */
export function isReinsurancePremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

