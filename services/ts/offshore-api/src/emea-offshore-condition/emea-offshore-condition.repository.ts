// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-condition - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaOffshoreCondition } from './emea-offshore-condition.model';

export class EmeaOffshoreConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaOffshoreCondition[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", contact_email AS "contactEmail" FROM qnm.emea_offshore_condition WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByConditionNo(conditionNo: string): Promise<EmeaOffshoreCondition[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", contact_email AS "contactEmail" FROM qnm.emea_offshore_condition WHERE condition_no = $1 ORDER BY offshore_ref LIMIT 100',
      [conditionNo],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreCondition[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCondition>(
      'SELECT condition_no AS "conditionNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", contact_email AS "contactEmail" FROM qnm.emea_offshore_condition WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea offshore condition flags for the nightly close. */
export function isEmeaOffshoreConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition posts before it reaches the ledger. */
export function isEmeaOffshoreConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition screens for the quarter-end accrual. */
export function isEmeaOffshoreConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition reverses for the claims handler queue. */
export function isEmeaOffshoreConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition validates when the surveyor report arrives. */
export function isEmeaOffshoreConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition reports on for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition approves for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition reports on for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition posts after the broker amends the slip. */
export function isEmeaOffshoreConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition recalculates before it reaches the ledger. */
export function isEmeaOffshoreConditionWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition enriches so finance can reconcile. */
export function isEmeaOffshoreConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

