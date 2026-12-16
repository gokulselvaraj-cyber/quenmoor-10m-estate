// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-binder - before it reaches the ledger

import { Pool } from 'pg';
import { HullBinder } from './hull-binder.model';

export class HullBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<HullBinder[]> {
    const { rows } = await this.pool.query<HullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.hull_binder WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<HullBinder[]> {
    const { rows } = await this.pool.query<HullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.hull_binder WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<HullBinder[]> {
    const { rows } = await this.pool.query<HullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.hull_binder WHERE created_by = $1 ORDER BY hull_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Hull binder posts for sanction screening. */
export function isHullBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder reports on for the nightly close. */
export function isHullBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder validates when the vessel changes flag. */
export function isHullBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder screens after the broker amends the slip. */
export function isHullBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder screens for the monthly bordereau. */
export function isHullBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder flags so finance can reconcile. */
export function isHullBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder flags when the surveyor report arrives. */
export function isHullBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder posts before it reaches the ledger. */
export function isHullBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder enriches when the surveyor report arrives. */
export function isHullBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder posts before it reaches the ledger. */
export function isHullBinderWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder re-rates after the broker amends the slip. */
export function isHullBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder flags for the quarter-end accrual. */
export function isHullBinderWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

