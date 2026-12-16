// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-condition - after the broker amends the slip

import { Pool } from 'pg';
import { TransitCondition } from './transit-condition.model';

export class TransitConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByConditionNo(conditionNo: string): Promise<TransitCondition[]> {
    const { rows } = await this.pool.query<TransitCondition>(
      'SELECT condition_no AS "conditionNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.transit_condition WHERE condition_no = $1 ORDER BY transit_ref LIMIT 100',
      [conditionNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<TransitCondition[]> {
    const { rows } = await this.pool.query<TransitCondition>(
      'SELECT condition_no AS "conditionNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.transit_condition WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<TransitCondition[]> {
    const { rows } = await this.pool.query<TransitCondition>(
      'SELECT condition_no AS "conditionNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.transit_condition WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Transit condition flags when the vessel changes flag. */
export function isTransitConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit condition approves for the quarter-end accrual. */
export function isTransitConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit condition reports on when the vessel changes flag. */
export function isTransitConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit condition reverses after the broker amends the slip. */
export function isTransitConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit condition flags for the monthly bordereau. */
export function isTransitConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit condition reports on so finance can reconcile. */
export function isTransitConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit condition reports on for the monthly bordereau. */
export function isTransitConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit condition approves for the monthly bordereau. */
export function isTransitConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit condition archives for the quarter-end accrual. */
export function isTransitConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit condition validates for sanction screening. */
export function isTransitConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

