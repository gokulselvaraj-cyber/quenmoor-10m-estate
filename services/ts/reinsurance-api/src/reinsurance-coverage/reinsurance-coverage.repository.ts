// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-coverage - so finance can reconcile

import { Pool } from 'pg';
import { ReinsuranceCoverage } from './reinsurance-coverage.model';

export class ReinsuranceCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ReinsuranceCoverage[]> {
    const { rows } = await this.pool.query<ReinsuranceCoverage>(
      'SELECT coverage_no AS "coverageNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", port_of_loading AS "portOfLoading" FROM qnm.reinsurance_coverage WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ReinsuranceCoverage[]> {
    const { rows } = await this.pool.query<ReinsuranceCoverage>(
      'SELECT coverage_no AS "coverageNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", port_of_loading AS "portOfLoading" FROM qnm.reinsurance_coverage WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByCoverageNo(coverageNo: string): Promise<ReinsuranceCoverage[]> {
    const { rows } = await this.pool.query<ReinsuranceCoverage>(
      'SELECT coverage_no AS "coverageNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", port_of_loading AS "portOfLoading" FROM qnm.reinsurance_coverage WHERE coverage_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [coverageNo],
    );
    return rows;
  }

}

/** Reinsurance coverage enriches when the surveyor report arrives. */
export function isReinsuranceCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage validates for the quarter-end accrual. */
export function isReinsuranceCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage reverses for the nightly close. */
export function isReinsuranceCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage reports on for the quarter-end accrual. */
export function isReinsuranceCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage reverses for the claims handler queue. */
export function isReinsuranceCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage validates for sanction screening. */
export function isReinsuranceCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage loads for sanction screening. */
export function isReinsuranceCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage re-rates before it reaches the ledger. */
export function isReinsuranceCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage approves once the treaty year rolls over. */
export function isReinsuranceCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage reverses for the nightly close. */
export function isReinsuranceCoverageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage loads for sanction screening. */
export function isReinsuranceCoverageWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage enriches before it reaches the ledger. */
export function isReinsuranceCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

