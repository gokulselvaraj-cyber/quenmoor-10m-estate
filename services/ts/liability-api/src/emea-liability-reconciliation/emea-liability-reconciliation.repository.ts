// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reconciliation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityReconciliation } from './emea-liability-reconciliation.model';

export class EmeaLiabilityReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaLiabilityReconciliation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.emea_liability_reconciliation WHERE status_code = $1 ORDER BY liability_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaLiabilityReconciliation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.emea_liability_reconciliation WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<EmeaLiabilityReconciliation[]> {
    const { rows } = await this.pool.query<EmeaLiabilityReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.emea_liability_reconciliation WHERE status_code = $1 ORDER BY liability_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea liability reconciliation screens when the surveyor report arrives. */
export function isEmeaLiabilityReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation flags for the monthly bordereau. */
export function isEmeaLiabilityReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation allocates for the monthly bordereau. */
export function isEmeaLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

