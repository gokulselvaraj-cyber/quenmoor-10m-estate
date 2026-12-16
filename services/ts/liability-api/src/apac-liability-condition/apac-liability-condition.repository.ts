// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-condition - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacLiabilityCondition } from './apac-liability-condition.model';

export class ApacLiabilityConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacLiabilityCondition[]> {
    const { rows } = await this.pool.query<ApacLiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_liability_condition WHERE created_by = $1 ORDER BY liability_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityCondition[]> {
    const { rows } = await this.pool.query<ApacLiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_liability_condition WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByConditionNo(conditionNo: string): Promise<ApacLiabilityCondition[]> {
    const { rows } = await this.pool.query<ApacLiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_liability_condition WHERE condition_no = $1 ORDER BY liability_ref LIMIT 100',
      [conditionNo],
    );
    return rows;
  }

}

/** Apac liability condition flags so finance can reconcile. */
export function isApacLiabilityConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition reconciles for the claims handler queue. */
export function isApacLiabilityConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition validates for the claims handler queue. */
export function isApacLiabilityConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition reports on for the claims handler queue. */
export function isApacLiabilityConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition reverses once the treaty year rolls over. */
export function isApacLiabilityConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition extracts for sanction screening. */
export function isApacLiabilityConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability condition reverses after the broker amends the slip. */
export function isApacLiabilityConditionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition reconciles for the nightly close. */
export function isApacLiabilityConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition approves before it reaches the ledger. */
export function isApacLiabilityConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition archives for the quarter-end accrual. */
export function isApacLiabilityConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition recalculates for the nightly close. */
export function isApacLiabilityConditionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition re-rates for the claims handler queue. */
export function isApacLiabilityConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

