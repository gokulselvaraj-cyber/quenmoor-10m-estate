// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-coverage - for the nightly close

import { Pool } from 'pg';
import { EmeaReinsuranceCoverage } from './emea-reinsurance-coverage.model';

export class EmeaReinsuranceCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaReinsuranceCoverage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCoverage>(
      'SELECT coverage_no AS "coverageNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", priority AS "priority" FROM qnm.emea_reinsurance_coverage WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaReinsuranceCoverage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCoverage>(
      'SELECT coverage_no AS "coverageNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", priority AS "priority" FROM qnm.emea_reinsurance_coverage WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaReinsuranceCoverage[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCoverage>(
      'SELECT coverage_no AS "coverageNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", priority AS "priority" FROM qnm.emea_reinsurance_coverage WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea reinsurance coverage reverses once the treaty year rolls over. */
export function isEmeaReinsuranceCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage validates for the monthly bordereau. */
export function isEmeaReinsuranceCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage validates for the quarter-end accrual. */
export function isEmeaReinsuranceCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage recalculates before it reaches the ledger. */
export function isEmeaReinsuranceCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage flags when the surveyor report arrives. */
export function isEmeaReinsuranceCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage re-rates for the nightly close. */
export function isEmeaReinsuranceCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

