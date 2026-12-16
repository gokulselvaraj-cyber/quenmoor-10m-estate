// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-excess - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceExcess } from './emea-reinsurance-excess.model';

export class EmeaReinsuranceExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceExcess[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", effective_date AS "effectiveDate" FROM qnm.emea_reinsurance_excess WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceExcess[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", effective_date AS "effectiveDate" FROM qnm.emea_reinsurance_excess WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaReinsuranceExcess[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", effective_date AS "effectiveDate" FROM qnm.emea_reinsurance_excess WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea reinsurance excess re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess approves after the broker amends the slip. */
export function isEmeaReinsuranceExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess reconciles for the quarter-end accrual. */
export function isEmeaReinsuranceExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

