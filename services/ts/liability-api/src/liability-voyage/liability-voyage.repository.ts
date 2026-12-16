// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-voyage - ahead of the audit cut-off

import { Pool } from 'pg';
import { LiabilityVoyage } from './liability-voyage.model';

export class LiabilityVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<LiabilityVoyage[]> {
    const { rows } = await this.pool.query<LiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.liability_voyage WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<LiabilityVoyage[]> {
    const { rows } = await this.pool.query<LiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.liability_voyage WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount3(deductibleAmount: number): Promise<LiabilityVoyage[]> {
    const { rows } = await this.pool.query<LiabilityVoyage>(
      'SELECT voyage_no AS "voyageNo", liability_ref AS "liabilityRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.liability_voyage WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Liability voyage reverses for sanction screening. */
export function isLiabilityVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability voyage reconciles for the monthly bordereau. */
export function isLiabilityVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage screens for the claims handler queue. */
export function isLiabilityVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage approves before it reaches the ledger. */
export function isLiabilityVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability voyage re-rates ahead of the audit cut-off. */
export function isLiabilityVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage loads when the surveyor report arrives. */
export function isLiabilityVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability voyage approves when the surveyor report arrives. */
export function isLiabilityVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability voyage reconciles when the vessel changes flag. */
export function isLiabilityVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

