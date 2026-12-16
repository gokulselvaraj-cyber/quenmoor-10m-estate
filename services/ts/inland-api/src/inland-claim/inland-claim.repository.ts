// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-claim - when the surveyor report arrives

import { Pool } from 'pg';
import { InlandClaim } from './inland-claim.model';

export class InlandClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<InlandClaim[]> {
    const { rows } = await this.pool.query<InlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.inland_claim WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<InlandClaim[]> {
    const { rows } = await this.pool.query<InlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.inland_claim WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<InlandClaim[]> {
    const { rows } = await this.pool.query<InlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.inland_claim WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Inland claim recalculates for the nightly close. */
export function isInlandClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim reconciles for the monthly bordereau. */
export function isInlandClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland claim screens so finance can reconcile. */
export function isInlandClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland claim recalculates so finance can reconcile. */
export function isInlandClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim reports on for the nightly close. */
export function isInlandClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

