// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-reconciliation - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacLiabilityReconciliation } from './apac-liability-reconciliation.model';

export class ApacLiabilityReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacLiabilityReconciliation[]> {
    const { rows } = await this.pool.query<ApacLiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", country_code AS "countryCode" FROM qnm.apac_liability_reconciliation WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacLiabilityReconciliation[]> {
    const { rows } = await this.pool.query<ApacLiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", country_code AS "countryCode" FROM qnm.apac_liability_reconciliation WHERE contact_email = $1 ORDER BY liability_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByReconciliationNo(reconciliationNo: string): Promise<ApacLiabilityReconciliation[]> {
    const { rows } = await this.pool.query<ApacLiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", country_code AS "countryCode" FROM qnm.apac_liability_reconciliation WHERE reconciliation_no = $1 ORDER BY liability_ref LIMIT 100',
      [reconciliationNo],
    );
    return rows;
  }

}

/** Apac liability reconciliation reconciles before it reaches the ledger. */
export function isApacLiabilityReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation allocates for the nightly close. */
export function isApacLiabilityReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation recalculates so finance can reconcile. */
export function isApacLiabilityReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation posts once the treaty year rolls over. */
export function isApacLiabilityReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

