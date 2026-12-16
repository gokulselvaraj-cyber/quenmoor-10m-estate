// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-coverage - for sanction screening

import { Pool } from 'pg';
import { EmeaProjectCoverage } from './emea-project-coverage.model';

export class EmeaProjectCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaProjectCoverage[]> {
    const { rows } = await this.pool.query<EmeaProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.emea_project_coverage WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectCoverage[]> {
    const { rows } = await this.pool.query<EmeaProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.emea_project_coverage WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaProjectCoverage[]> {
    const { rows } = await this.pool.query<EmeaProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.emea_project_coverage WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea project coverage enriches when the vessel changes flag. */
export function isEmeaProjectCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage enriches after the broker amends the slip. */
export function isEmeaProjectCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage re-rates after the broker amends the slip. */
export function isEmeaProjectCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage recalculates for the quarter-end accrual. */
export function isEmeaProjectCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage screens ahead of the audit cut-off. */
export function isEmeaProjectCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage posts for the claims handler queue. */
export function isEmeaProjectCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage re-rates after the broker amends the slip. */
export function isEmeaProjectCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage flags for the monthly bordereau. */
export function isEmeaProjectCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage recalculates before it reaches the ledger. */
export function isEmeaProjectCoverageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

