// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-condition - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaReinsuranceCondition } from './emea-reinsurance-condition.model';

export class EmeaReinsuranceConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaReinsuranceCondition[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", deductible_amount AS "deductibleAmount" FROM qnm.emea_reinsurance_condition WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByConditionNo(conditionNo: string): Promise<EmeaReinsuranceCondition[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", deductible_amount AS "deductibleAmount" FROM qnm.emea_reinsurance_condition WHERE condition_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [conditionNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaReinsuranceCondition[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", deductible_amount AS "deductibleAmount" FROM qnm.emea_reinsurance_condition WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea reinsurance condition allocates for the nightly close. */
export function isEmeaReinsuranceConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition archives before it reaches the ledger. */
export function isEmeaReinsuranceConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition archives for the nightly close. */
export function isEmeaReinsuranceConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition allocates for the quarter-end accrual. */
export function isEmeaReinsuranceConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition enriches for the nightly close. */
export function isEmeaReinsuranceConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition reports on when the surveyor report arrives. */
export function isEmeaReinsuranceConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition extracts so finance can reconcile. */
export function isEmeaReinsuranceConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

