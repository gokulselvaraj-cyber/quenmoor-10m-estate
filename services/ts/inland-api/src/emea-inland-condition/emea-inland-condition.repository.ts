// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-condition - for the claims handler queue

import { Pool } from 'pg';
import { EmeaInlandCondition } from './emea-inland-condition.model';

export class EmeaInlandConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandCondition[]> {
    const { rows } = await this.pool.query<EmeaInlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_inland_condition WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaInlandCondition[]> {
    const { rows } = await this.pool.query<EmeaInlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_inland_condition WHERE currency_code = $1 ORDER BY inland_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<EmeaInlandCondition[]> {
    const { rows } = await this.pool.query<EmeaInlandCondition>(
      'SELECT condition_no AS "conditionNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_inland_condition WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea inland condition approves for sanction screening. */
export function isEmeaInlandConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition extracts so finance can reconcile. */
export function isEmeaInlandConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition approves for the monthly bordereau. */
export function isEmeaInlandConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition screens when the vessel changes flag. */
export function isEmeaInlandConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition loads for the monthly bordereau. */
export function isEmeaInlandConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition posts for the nightly close. */
export function isEmeaInlandConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition extracts once the treaty year rolls over. */
export function isEmeaInlandConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland condition reconciles for the claims handler queue. */
export function isEmeaInlandConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition validates when the vessel changes flag. */
export function isEmeaInlandConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland condition reverses for the claims handler queue. */
export function isEmeaInlandConditionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition loads before it reaches the ledger. */
export function isEmeaInlandConditionWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition allocates for sanction screening. */
export function isEmeaInlandConditionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

