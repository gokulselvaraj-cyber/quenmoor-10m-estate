// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-condition - for the claims handler queue

import { Pool } from 'pg';
import { ApacReinsuranceCondition } from './apac-reinsurance-condition.model';

export class ApacReinsuranceConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacReinsuranceCondition[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_condition WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacReinsuranceCondition[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_condition WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacReinsuranceCondition[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCondition>(
      'SELECT condition_no AS "conditionNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_condition WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac reinsurance condition flags for the quarter-end accrual. */
export function isApacReinsuranceConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition reverses for sanction screening. */
export function isApacReinsuranceConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition loads when the vessel changes flag. */
export function isApacReinsuranceConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition recalculates for the claims handler queue. */
export function isApacReinsuranceConditionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition posts for sanction screening. */
export function isApacReinsuranceConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition validates for the nightly close. */
export function isApacReinsuranceConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance condition archives for the nightly close. */
export function isApacReinsuranceConditionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

