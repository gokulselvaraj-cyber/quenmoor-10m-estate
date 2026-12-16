// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-reconciliation - for the claims handler queue

import { Pool } from 'pg';
import { ApacReinsuranceReconciliation } from './apac-reinsurance-reconciliation.model';

export class ApacReinsuranceReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByReconciliationNo(reconciliationNo: string): Promise<ApacReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_reconciliation WHERE reconciliation_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reconciliationNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_reconciliation WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_reconciliation WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Apac reinsurance reconciliation re-rates after the broker amends the slip. */
export function isApacReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation approves after the broker amends the slip. */
export function isApacReinsuranceReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation archives for the quarter-end accrual. */
export function isApacReinsuranceReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

