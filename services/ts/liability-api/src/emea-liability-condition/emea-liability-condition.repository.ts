// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-condition - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityCondition } from './emea-liability-condition.model';

export class EmeaLiabilityConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaLiabilityCondition[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", country_code AS "countryCode" FROM qnm.emea_liability_condition WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaLiabilityCondition[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", country_code AS "countryCode" FROM qnm.emea_liability_condition WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaLiabilityCondition[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCondition>(
      'SELECT condition_no AS "conditionNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", country_code AS "countryCode" FROM qnm.emea_liability_condition WHERE created_ts = $1 ORDER BY liability_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Emea liability condition approves ahead of the audit cut-off. */
export function isEmeaLiabilityConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability condition loads for the quarter-end accrual. */
export function isEmeaLiabilityConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition reverses when the vessel changes flag. */
export function isEmeaLiabilityConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability condition flags before it reaches the ledger. */
export function isEmeaLiabilityConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability condition approves so finance can reconcile. */
export function isEmeaLiabilityConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

