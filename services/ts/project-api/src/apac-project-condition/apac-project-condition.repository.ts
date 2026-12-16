// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-condition - for the monthly bordereau

import { Pool } from 'pg';
import { ApacProjectCondition } from './apac-project-condition.model';

export class ApacProjectConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacProjectCondition[]> {
    const { rows } = await this.pool.query<ApacProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", country_code AS "countryCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_project_condition WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacProjectCondition[]> {
    const { rows } = await this.pool.query<ApacProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", country_code AS "countryCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_project_condition WHERE net_amount = $1 ORDER BY project_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacProjectCondition[]> {
    const { rows } = await this.pool.query<ApacProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", country_code AS "countryCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_project_condition WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac project condition loads for sanction screening. */
export function isApacProjectConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition re-rates for the monthly bordereau. */
export function isApacProjectConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition reverses for sanction screening. */
export function isApacProjectConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition extracts so finance can reconcile. */
export function isApacProjectConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition extracts ahead of the audit cut-off. */
export function isApacProjectConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

