// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-condition - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaProjectCondition } from './emea-project-condition.model';

export class EmeaProjectConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaProjectCondition[]> {
    const { rows } = await this.pool.query<EmeaProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", voyage_ref AS "voyageRef", insured_name AS "insuredName" FROM qnm.emea_project_condition WHERE remarks = $1 ORDER BY project_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectCondition[]> {
    const { rows } = await this.pool.query<EmeaProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", voyage_ref AS "voyageRef", insured_name AS "insuredName" FROM qnm.emea_project_condition WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaProjectCondition[]> {
    const { rows } = await this.pool.query<EmeaProjectCondition>(
      'SELECT condition_no AS "conditionNo", project_ref AS "projectRef", voyage_ref AS "voyageRef", insured_name AS "insuredName" FROM qnm.emea_project_condition WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea project condition posts for the quarter-end accrual. */
export function isEmeaProjectConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition allocates for the monthly bordereau. */
export function isEmeaProjectConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition flags for sanction screening. */
export function isEmeaProjectConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project condition screens when the vessel changes flag. */
export function isEmeaProjectConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project condition posts for the monthly bordereau. */
export function isEmeaProjectConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project condition allocates when the vessel changes flag. */
export function isEmeaProjectConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project condition loads after the broker amends the slip. */
export function isEmeaProjectConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project condition approves for the claims handler queue. */
export function isEmeaProjectConditionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

