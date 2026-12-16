// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-reconciliation - for the monthly bordereau

import { Pool } from 'pg';
import { ReinsuranceReconciliation } from './reinsurance-reconciliation.model';

export class ReinsuranceReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<ReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.reinsurance_reconciliation WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<ReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.reinsurance_reconciliation WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<ReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.reinsurance_reconciliation WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Reinsurance reconciliation recalculates when the surveyor report arrives. */
export function isReinsuranceReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation validates so finance can reconcile. */
export function isReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reverses for sanction screening. */
export function isReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

