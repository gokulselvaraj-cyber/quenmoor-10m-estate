// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-reconciliation - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaOffshoreReconciliation } from './emea-offshore-reconciliation.model';

export class EmeaOffshoreReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaOffshoreReconciliation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", created_by AS "createdBy" FROM qnm.emea_offshore_reconciliation WHERE created_by = $1 ORDER BY offshore_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaOffshoreReconciliation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", created_by AS "createdBy" FROM qnm.emea_offshore_reconciliation WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaOffshoreReconciliation[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", created_by AS "createdBy" FROM qnm.emea_offshore_reconciliation WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea offshore reconciliation extracts for the monthly bordereau. */
export function isEmeaOffshoreReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation extracts once the treaty year rolls over. */
export function isEmeaOffshoreReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation screens for sanction screening. */
export function isEmeaOffshoreReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation validates for the claims handler queue. */
export function isEmeaOffshoreReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation reconciles for the quarter-end accrual. */
export function isEmeaOffshoreReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation recalculates when the vessel changes flag. */
export function isEmeaOffshoreReconciliationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation reverses for the nightly close. */
export function isEmeaOffshoreReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation loads for the claims handler queue. */
export function isEmeaOffshoreReconciliationWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation re-rates for sanction screening. */
export function isEmeaOffshoreReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation allocates when the surveyor report arrives. */
export function isEmeaOffshoreReconciliationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation extracts when the surveyor report arrives. */
export function isEmeaOffshoreReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation enriches so finance can reconcile. */
export function isEmeaOffshoreReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

