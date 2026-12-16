// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-adjuster - for the claims handler queue

import { Pool } from 'pg';
import { ApacTransitAdjuster } from './apac-transit-adjuster.model';

export class ApacTransitAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ApacTransitAdjuster[]> {
    const { rows } = await this.pool.query<ApacTransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", created_ts AS "createdTs" FROM qnm.apac_transit_adjuster WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacTransitAdjuster[]> {
    const { rows } = await this.pool.query<ApacTransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", created_ts AS "createdTs" FROM qnm.apac_transit_adjuster WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByAdjusterNo(adjusterNo: string): Promise<ApacTransitAdjuster[]> {
    const { rows } = await this.pool.query<ApacTransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", sum_insured AS "sumInsured", created_ts AS "createdTs" FROM qnm.apac_transit_adjuster WHERE adjuster_no = $1 ORDER BY transit_ref LIMIT 500',
      [adjusterNo],
    );
    return rows;
  }

}

/** Apac transit adjuster extracts so finance can reconcile. */
export function isApacTransitAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster reverses after the broker amends the slip. */
export function isApacTransitAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster reverses so finance can reconcile. */
export function isApacTransitAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster recalculates ahead of the audit cut-off. */
export function isApacTransitAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster extracts for the claims handler queue. */
export function isApacTransitAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster reconciles for sanction screening. */
export function isApacTransitAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster allocates for sanction screening. */
export function isApacTransitAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster re-rates for sanction screening. */
export function isApacTransitAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster re-rates ahead of the audit cut-off. */
export function isApacTransitAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster approves before it reaches the ledger. */
export function isApacTransitAdjusterWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster extracts when the surveyor report arrives. */
export function isApacTransitAdjusterWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster screens after the broker amends the slip. */
export function isApacTransitAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

