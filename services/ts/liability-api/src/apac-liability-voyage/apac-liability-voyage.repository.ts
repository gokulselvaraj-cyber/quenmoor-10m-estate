// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-voyage - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacLiabilityVoyage } from './apac-liability-voyage.model';

export class ApacLiabilityVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacLiabilityVoyage[]> {
    const { rows } = await this.pool.query<ApacLiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.apac_liability_voyage WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityVoyage[]> {
    const { rows } = await this.pool.query<ApacLiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.apac_liability_voyage WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacLiabilityVoyage[]> {
    const { rows } = await this.pool.query<ApacLiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", rate_pct AS "ratePct" FROM qnm.apac_liability_voyage WHERE quantity = $1 ORDER BY liability_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Apac liability voyage reverses before it reaches the ledger. */
export function isApacLiabilityVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability voyage reports on ahead of the audit cut-off. */
export function isApacLiabilityVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability voyage screens for the claims handler queue. */
export function isApacLiabilityVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability voyage approves after the broker amends the slip. */
export function isApacLiabilityVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability voyage recalculates for the monthly bordereau. */
export function isApacLiabilityVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

