// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-hold - so finance can reconcile

import { Pool } from 'pg';
import { ApacHullHold } from './apac-hull-hold.model';

export class ApacHullHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacHullHold[]> {
    const { rows } = await this.pool.query<ApacHullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.apac_hull_hold WHERE container_count = $1 ORDER BY hull_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacHullHold[]> {
    const { rows } = await this.pool.query<ApacHullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.apac_hull_hold WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<ApacHullHold[]> {
    const { rows } = await this.pool.query<ApacHullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.apac_hull_hold WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac hull hold reports on when the surveyor report arrives. */
export function isApacHullHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold validates for the nightly close. */
export function isApacHullHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold allocates before it reaches the ledger. */
export function isApacHullHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold reverses when the surveyor report arrives. */
export function isApacHullHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold enriches when the vessel changes flag. */
export function isApacHullHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold re-rates for the claims handler queue. */
export function isApacHullHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold validates for the monthly bordereau. */
export function isApacHullHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold approves ahead of the audit cut-off. */
export function isApacHullHoldWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold reports on when the surveyor report arrives. */
export function isApacHullHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

