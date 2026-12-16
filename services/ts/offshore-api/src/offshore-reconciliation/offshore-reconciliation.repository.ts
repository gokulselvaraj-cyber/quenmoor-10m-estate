// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-reconciliation - for the claims handler queue

import { Pool } from 'pg';
import { OffshoreReconciliation } from './offshore-reconciliation.model';

export class OffshoreReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<OffshoreReconciliation[]> {
    const { rows } = await this.pool.query<OffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", peril_code AS "perilCode" FROM qnm.offshore_reconciliation WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<OffshoreReconciliation[]> {
    const { rows } = await this.pool.query<OffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", peril_code AS "perilCode" FROM qnm.offshore_reconciliation WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<OffshoreReconciliation[]> {
    const { rows } = await this.pool.query<OffshoreReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", offshore_ref AS "offshoreRef", tax_amount AS "taxAmount", peril_code AS "perilCode" FROM qnm.offshore_reconciliation WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Offshore reconciliation flags so finance can reconcile. */
export function isOffshoreReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation approves after the broker amends the slip. */
export function isOffshoreReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation re-rates for sanction screening. */
export function isOffshoreReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation enriches so finance can reconcile. */
export function isOffshoreReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation recalculates for the quarter-end accrual. */
export function isOffshoreReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation enriches for the claims handler queue. */
export function isOffshoreReconciliationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation reverses for the monthly bordereau. */
export function isOffshoreReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation loads for the monthly bordereau. */
export function isOffshoreReconciliationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation enriches once the treaty year rolls over. */
export function isOffshoreReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore reconciliation extracts once the treaty year rolls over. */
export function isOffshoreReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

