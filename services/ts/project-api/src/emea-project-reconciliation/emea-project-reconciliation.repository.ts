// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reconciliation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaProjectReconciliation } from './emea-project-reconciliation.model';

export class EmeaProjectReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaProjectReconciliation[]> {
    const { rows } = await this.pool.query<EmeaProjectReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", project_ref AS "projectRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.emea_project_reconciliation WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaProjectReconciliation[]> {
    const { rows } = await this.pool.query<EmeaProjectReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", project_ref AS "projectRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.emea_project_reconciliation WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaProjectReconciliation[]> {
    const { rows } = await this.pool.query<EmeaProjectReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", project_ref AS "projectRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.emea_project_reconciliation WHERE tax_amount = $1 ORDER BY project_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea project reconciliation extracts when the vessel changes flag. */
export function isEmeaProjectReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation screens before it reaches the ledger. */
export function isEmeaProjectReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation posts ahead of the audit cut-off. */
export function isEmeaProjectReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation allocates after the broker amends the slip. */
export function isEmeaProjectReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

