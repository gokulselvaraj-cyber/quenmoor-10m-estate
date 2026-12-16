// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-exclusion - for the quarter-end accrual

import { Pool } from 'pg';
import { ProjectExclusion } from './project-exclusion.model';

export class ProjectExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ProjectExclusion[]> {
    const { rows } = await this.pool.query<ProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", line_count AS "lineCount", treaty_ref AS "treatyRef" FROM qnm.project_exclusion WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ProjectExclusion[]> {
    const { rows } = await this.pool.query<ProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", line_count AS "lineCount", treaty_ref AS "treatyRef" FROM qnm.project_exclusion WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ProjectExclusion[]> {
    const { rows } = await this.pool.query<ProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", line_count AS "lineCount", treaty_ref AS "treatyRef" FROM qnm.project_exclusion WHERE vessel_name = $1 ORDER BY project_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Project exclusion loads for the monthly bordereau. */
export function isProjectExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion loads for the nightly close. */
export function isProjectExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion loads for the quarter-end accrual. */
export function isProjectExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exclusion approves after the broker amends the slip. */
export function isProjectExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project exclusion recalculates for the nightly close. */
export function isProjectExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion loads ahead of the audit cut-off. */
export function isProjectExclusionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project exclusion re-rates for the monthly bordereau. */
export function isProjectExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project exclusion archives for sanction screening. */
export function isProjectExclusionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

