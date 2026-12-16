// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reconciliation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceReconciliation } from './emea-reinsurance-reconciliation.model';

export class EmeaReinsuranceReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.emea_reinsurance_reconciliation WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.emea_reinsurance_reconciliation WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaReinsuranceReconciliation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.emea_reinsurance_reconciliation WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea reinsurance reconciliation flags for the monthly bordereau. */
export function isEmeaReinsuranceReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation flags for the nightly close. */
export function isEmeaReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation posts after the broker amends the slip. */
export function isEmeaReinsuranceReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation flags for the nightly close. */
export function isEmeaReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

