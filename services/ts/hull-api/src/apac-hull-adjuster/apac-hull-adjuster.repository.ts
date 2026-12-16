// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-adjuster - for the claims handler queue

import { Pool } from 'pg';
import { ApacHullAdjuster } from './apac-hull-adjuster.model';

export class ApacHullAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<ApacHullAdjuster[]> {
    const { rows } = await this.pool.query<ApacHullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", status_code AS "statusCode" FROM qnm.apac_hull_adjuster WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacHullAdjuster[]> {
    const { rows } = await this.pool.query<ApacHullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", status_code AS "statusCode" FROM qnm.apac_hull_adjuster WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<ApacHullAdjuster[]> {
    const { rows } = await this.pool.query<ApacHullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", status_code AS "statusCode" FROM qnm.apac_hull_adjuster WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac hull adjuster validates for the nightly close. */
export function isApacHullAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster archives when the vessel changes flag. */
export function isApacHullAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster allocates for the claims handler queue. */
export function isApacHullAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster enriches ahead of the audit cut-off. */
export function isApacHullAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster enriches for the monthly bordereau. */
export function isApacHullAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster validates once the treaty year rolls over. */
export function isApacHullAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster enriches for sanction screening. */
export function isApacHullAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster enriches once the treaty year rolls over. */
export function isApacHullAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster posts ahead of the audit cut-off. */
export function isApacHullAdjusterWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster reconciles when the surveyor report arrives. */
export function isApacHullAdjusterWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster posts once the treaty year rolls over. */
export function isApacHullAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster allocates for the quarter-end accrual. */
export function isApacHullAdjusterWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

