// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reconciliation - so finance can reconcile

import { Pool } from 'pg';
import { LiabilityReconciliation } from './liability-reconciliation.model';

export class LiabilityReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<LiabilityReconciliation[]> {
    const { rows } = await this.pool.query<LiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.liability_reconciliation WHERE priority = $1 ORDER BY liability_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<LiabilityReconciliation[]> {
    const { rows } = await this.pool.query<LiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.liability_reconciliation WHERE insured_name = $1 ORDER BY liability_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<LiabilityReconciliation[]> {
    const { rows } = await this.pool.query<LiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.liability_reconciliation WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Liability reconciliation loads when the vessel changes flag. */
export function isLiabilityReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation approves for the claims handler queue. */
export function isLiabilityReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation screens for the claims handler queue. */
export function isLiabilityReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reconciliation screens before it reaches the ledger. */
export function isLiabilityReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation posts so finance can reconcile. */
export function isLiabilityReconciliationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation screens before it reaches the ledger. */
export function isLiabilityReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation validates for the monthly bordereau. */
export function isLiabilityReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reconciliation re-rates once the treaty year rolls over. */
export function isLiabilityReconciliationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

