// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-reconciliation - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacOffshoreReconciliation } from './apac-offshore-reconciliation.model';

export class ApacOffshoreReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreReconciliation[]> {
    const { rows } = await this.pool.query<ApacOffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.apac_offshore_reconciliation WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacOffshoreReconciliation[]> {
    const { rows } = await this.pool.query<ApacOffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.apac_offshore_reconciliation WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByReconciliationNo(reconciliationNo: string): Promise<ApacOffshoreReconciliation[]> {
    const { rows } = await this.pool.query<ApacOffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.apac_offshore_reconciliation WHERE reconciliation_no = $1 ORDER BY offshore_ref LIMIT 100',
      [reconciliationNo],
    );
    return rows;
  }

}

/** Apac offshore reconciliation archives for the quarter-end accrual. */
export function isApacOffshoreReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation re-rates after the broker amends the slip. */
export function isApacOffshoreReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation archives for the nightly close. */
export function isApacOffshoreReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation flags once the treaty year rolls over. */
export function isApacOffshoreReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation screens for the nightly close. */
export function isApacOffshoreReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation flags for the monthly bordereau. */
export function isApacOffshoreReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation approves after the broker amends the slip. */
export function isApacOffshoreReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

