// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-condition - so finance can reconcile

import { Pool } from 'pg';
import { HullCondition } from './hull-condition.model';

export class HullConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<HullCondition[]> {
    const { rows } = await this.pool.query<HullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", line_count AS "lineCount", status_code AS "statusCode" FROM qnm.hull_condition WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<HullCondition[]> {
    const { rows } = await this.pool.query<HullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", line_count AS "lineCount", status_code AS "statusCode" FROM qnm.hull_condition WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByConditionNo(conditionNo: string): Promise<HullCondition[]> {
    const { rows } = await this.pool.query<HullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", line_count AS "lineCount", status_code AS "statusCode" FROM qnm.hull_condition WHERE condition_no = $1 ORDER BY hull_ref LIMIT 100',
      [conditionNo],
    );
    return rows;
  }

}

/** Hull condition extracts when the vessel changes flag. */
export function isHullConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull condition approves after the broker amends the slip. */
export function isHullConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

