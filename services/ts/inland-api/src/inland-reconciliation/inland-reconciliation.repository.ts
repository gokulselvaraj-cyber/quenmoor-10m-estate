// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-reconciliation - before it reaches the ledger

import { Pool } from 'pg';
import { InlandReconciliation } from './inland-reconciliation.model';

export class InlandReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<InlandReconciliation[]> {
    const { rows } = await this.pool.query<InlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.inland_reconciliation WHERE status_code = $1 ORDER BY inland_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<InlandReconciliation[]> {
    const { rows } = await this.pool.query<InlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.inland_reconciliation WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<InlandReconciliation[]> {
    const { rows } = await this.pool.query<InlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.inland_reconciliation WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Inland reconciliation recalculates so finance can reconcile. */
export function isInlandReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reconciliation re-rates so finance can reconcile. */
export function isInlandReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland reconciliation enriches for the quarter-end accrual. */
export function isInlandReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

