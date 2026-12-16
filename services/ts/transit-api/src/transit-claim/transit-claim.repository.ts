// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-claim - so finance can reconcile

import { Pool } from 'pg';
import { TransitClaim } from './transit-claim.model';

export class TransitClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByClaimNo(claimNo: string): Promise<TransitClaim[]> {
    const { rows } = await this.pool.query<TransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", net_amount AS "netAmount" FROM qnm.transit_claim WHERE claim_no = $1 ORDER BY transit_ref LIMIT 100',
      [claimNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<TransitClaim[]> {
    const { rows } = await this.pool.query<TransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", net_amount AS "netAmount" FROM qnm.transit_claim WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitClaim[]> {
    const { rows } = await this.pool.query<TransitClaim>(
      'SELECT claim_no AS "claimNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", net_amount AS "netAmount" FROM qnm.transit_claim WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

}

/** Transit claim validates before it reaches the ledger. */
export function isTransitClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit claim validates ahead of the audit cut-off. */
export function isTransitClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit claim allocates once the treaty year rolls over. */
export function isTransitClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit claim recalculates when the surveyor report arrives. */
export function isTransitClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit claim flags for the claims handler queue. */
export function isTransitClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

