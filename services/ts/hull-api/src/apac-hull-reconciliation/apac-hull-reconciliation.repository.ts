// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-reconciliation - after the broker amends the slip

import { Pool } from 'pg';
import { ApacHullReconciliation } from './apac-hull-reconciliation.model';

export class ApacHullReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacHullReconciliation[]> {
    const { rows } = await this.pool.query<ApacHullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", currency_code AS "currencyCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_hull_reconciliation WHERE quantity = $1 ORDER BY hull_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByReconciliationNo(reconciliationNo: string): Promise<ApacHullReconciliation[]> {
    const { rows } = await this.pool.query<ApacHullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", currency_code AS "currencyCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_hull_reconciliation WHERE reconciliation_no = $1 ORDER BY hull_ref LIMIT 100',
      [reconciliationNo],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacHullReconciliation[]> {
    const { rows } = await this.pool.query<ApacHullReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", hull_ref AS "hullRef", currency_code AS "currencyCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_hull_reconciliation WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac hull reconciliation posts for the quarter-end accrual. */
export function isApacHullReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation posts for the monthly bordereau. */
export function isApacHullReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation allocates once the treaty year rolls over. */
export function isApacHullReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation recalculates once the treaty year rolls over. */
export function isApacHullReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation re-rates so finance can reconcile. */
export function isApacHullReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation screens when the surveyor report arrives. */
export function isApacHullReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation allocates once the treaty year rolls over. */
export function isApacHullReconciliationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reconciliation enriches for the monthly bordereau. */
export function isApacHullReconciliationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

