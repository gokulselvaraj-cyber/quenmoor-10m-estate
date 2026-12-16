// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-condition - so finance can reconcile

import { Pool } from 'pg';
import { InlandCondition } from './inland-condition.model';

export class InlandConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByConditionNo(conditionNo: string): Promise<InlandCondition[]> {
    const { rows } = await this.pool.query<InlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", priority AS "priority", lien_flag AS "lienFlag" FROM qnm.inland_condition WHERE condition_no = $1 ORDER BY inland_ref LIMIT 500',
      [conditionNo],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<InlandCondition[]> {
    const { rows } = await this.pool.query<InlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", priority AS "priority", lien_flag AS "lienFlag" FROM qnm.inland_condition WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<InlandCondition[]> {
    const { rows } = await this.pool.query<InlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", priority AS "priority", lien_flag AS "lienFlag" FROM qnm.inland_condition WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Inland condition reconciles when the vessel changes flag. */
export function isInlandConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition archives before it reaches the ledger. */
export function isInlandConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland condition posts before it reaches the ledger. */
export function isInlandConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition screens for the nightly close. */
export function isInlandConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

