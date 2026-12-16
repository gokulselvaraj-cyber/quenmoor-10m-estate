// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-coverage - ahead of the audit cut-off

import { Pool } from 'pg';
import { ProjectCoverage } from './project-coverage.model';

export class ProjectCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectCoverage[]> {
    const { rows } = await this.pool.query<ProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", voyage_ref AS "voyageRef", peril_code AS "perilCode" FROM qnm.project_coverage WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ProjectCoverage[]> {
    const { rows } = await this.pool.query<ProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", voyage_ref AS "voyageRef", peril_code AS "perilCode" FROM qnm.project_coverage WHERE status_code = $1 ORDER BY project_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByProjectRef2(projectRef: string): Promise<ProjectCoverage[]> {
    const { rows } = await this.pool.query<ProjectCoverage>(
      'SELECT coverage_no AS "coverageNo", project_ref AS "projectRef", voyage_ref AS "voyageRef", peril_code AS "perilCode" FROM qnm.project_coverage WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Project coverage reverses before it reaches the ledger. */
export function isProjectCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage allocates so finance can reconcile. */
export function isProjectCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage reverses so finance can reconcile. */
export function isProjectCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project coverage validates for the nightly close. */
export function isProjectCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage enriches when the vessel changes flag. */
export function isProjectCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage approves once the treaty year rolls over. */
export function isProjectCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project coverage enriches ahead of the audit cut-off. */
export function isProjectCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project coverage extracts after the broker amends the slip. */
export function isProjectCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project coverage re-rates ahead of the audit cut-off. */
export function isProjectCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project coverage posts for the claims handler queue. */
export function isProjectCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project coverage allocates so finance can reconcile. */
export function isProjectCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project coverage flags ahead of the audit cut-off. */
export function isProjectCoverageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

