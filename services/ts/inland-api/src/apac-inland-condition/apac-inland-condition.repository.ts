// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-condition - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacInlandCondition } from './apac-inland-condition.model';

export class ApacInlandConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacInlandCondition[]> {
    const { rows } = await this.pool.query<ApacInlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.apac_inland_condition WHERE peril_code = $1 ORDER BY inland_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByConditionNo(conditionNo: string): Promise<ApacInlandCondition[]> {
    const { rows } = await this.pool.query<ApacInlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.apac_inland_condition WHERE condition_no = $1 ORDER BY inland_ref LIMIT 100',
      [conditionNo],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<ApacInlandCondition[]> {
    const { rows } = await this.pool.query<ApacInlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.apac_inland_condition WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Apac inland condition re-rates before it reaches the ledger. */
export function isApacInlandConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition posts for the claims handler queue. */
export function isApacInlandConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition screens once the treaty year rolls over. */
export function isApacInlandConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition reports on for sanction screening. */
export function isApacInlandConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition flags for the quarter-end accrual. */
export function isApacInlandConditionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland condition approves when the vessel changes flag. */
export function isApacInlandConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland condition reverses for the nightly close. */
export function isApacInlandConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland condition validates when the vessel changes flag. */
export function isApacInlandConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition reports on when the vessel changes flag. */
export function isApacInlandConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland condition validates so finance can reconcile. */
export function isApacInlandConditionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition recalculates for the quarter-end accrual. */
export function isApacInlandConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland condition approves for sanction screening. */
export function isApacInlandConditionWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

