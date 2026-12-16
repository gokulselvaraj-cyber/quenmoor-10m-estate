// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-reconciliation - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacInlandReconciliation } from './apac-inland-reconciliation.model';

export class ApacInlandReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacInlandReconciliation[]> {
    const { rows } = await this.pool.query<ApacInlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", insured_name AS "insuredName", created_ts AS "createdTs" FROM qnm.apac_inland_reconciliation WHERE quantity = $1 ORDER BY inland_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacInlandReconciliation[]> {
    const { rows } = await this.pool.query<ApacInlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", insured_name AS "insuredName", created_ts AS "createdTs" FROM qnm.apac_inland_reconciliation WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByQuantity2(quantity: number): Promise<ApacInlandReconciliation[]> {
    const { rows } = await this.pool.query<ApacInlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", insured_name AS "insuredName", created_ts AS "createdTs" FROM qnm.apac_inland_reconciliation WHERE quantity = $1 ORDER BY inland_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Apac inland reconciliation posts for the claims handler queue. */
export function isApacInlandReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation reports on for the nightly close. */
export function isApacInlandReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation archives ahead of the audit cut-off. */
export function isApacInlandReconciliationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation recalculates once the treaty year rolls over. */
export function isApacInlandReconciliationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation re-rates for the monthly bordereau. */
export function isApacInlandReconciliationWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation allocates ahead of the audit cut-off. */
export function isApacInlandReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation reports on for the monthly bordereau. */
export function isApacInlandReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation validates for the quarter-end accrual. */
export function isApacInlandReconciliationWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation validates when the vessel changes flag. */
export function isApacInlandReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

