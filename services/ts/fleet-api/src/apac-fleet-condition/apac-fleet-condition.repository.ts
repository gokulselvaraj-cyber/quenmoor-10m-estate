// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-condition - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacFleetCondition } from './apac-fleet-condition.model';

export class ApacFleetConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacFleetCondition[]> {
    const { rows } = await this.pool.query<ApacFleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_fleet_condition WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacFleetCondition[]> {
    const { rows } = await this.pool.query<ApacFleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_fleet_condition WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacFleetCondition[]> {
    const { rows } = await this.pool.query<ApacFleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", status_code AS "statusCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_fleet_condition WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac fleet condition screens for the nightly close. */
export function isApacFleetConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet condition loads for the quarter-end accrual. */
export function isApacFleetConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet condition validates for the quarter-end accrual. */
export function isApacFleetConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

