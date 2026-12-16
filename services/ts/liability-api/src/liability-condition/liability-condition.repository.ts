// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-condition - so finance can reconcile

import { Pool } from 'pg';
import { LiabilityCondition } from './liability-condition.model';

export class LiabilityConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<LiabilityCondition[]> {
    const { rows } = await this.pool.query<LiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", approved_flag AS "approvedFlag" FROM qnm.liability_condition WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityCondition[]> {
    const { rows } = await this.pool.query<LiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", approved_flag AS "approvedFlag" FROM qnm.liability_condition WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<LiabilityCondition[]> {
    const { rows } = await this.pool.query<LiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", approved_flag AS "approvedFlag" FROM qnm.liability_condition WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Liability condition re-rates when the surveyor report arrives. */
export function isLiabilityConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability condition allocates ahead of the audit cut-off. */
export function isLiabilityConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability condition screens for the claims handler queue. */
export function isLiabilityConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability condition extracts when the vessel changes flag. */
export function isLiabilityConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability condition validates for the quarter-end accrual. */
export function isLiabilityConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability condition reports on for the nightly close. */
export function isLiabilityConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

