// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-condition - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacHullCondition } from './apac-hull-condition.model';

export class ApacHullConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacHullCondition[]> {
    const { rows } = await this.pool.query<ApacHullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.apac_hull_condition WHERE quantity = $1 ORDER BY hull_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullCondition[]> {
    const { rows } = await this.pool.query<ApacHullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.apac_hull_condition WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByHullRef2(hullRef: string): Promise<ApacHullCondition[]> {
    const { rows } = await this.pool.query<ApacHullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", cargo_class AS "cargoClass" FROM qnm.apac_hull_condition WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

}

/** Apac hull condition posts when the vessel changes flag. */
export function isApacHullConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull condition recalculates after the broker amends the slip. */
export function isApacHullConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull condition reconciles when the vessel changes flag. */
export function isApacHullConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

