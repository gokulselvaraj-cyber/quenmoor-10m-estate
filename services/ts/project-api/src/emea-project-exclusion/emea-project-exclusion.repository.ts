// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exclusion - for sanction screening

import { Pool } from 'pg';
import { EmeaProjectExclusion } from './emea-project-exclusion.model';

export class EmeaProjectExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaProjectExclusion[]> {
    const { rows } = await this.pool.query<EmeaProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", updated_ts AS "updatedTs", surveyor_ref AS "surveyorRef" FROM qnm.emea_project_exclusion WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectExclusion[]> {
    const { rows } = await this.pool.query<EmeaProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", updated_ts AS "updatedTs", surveyor_ref AS "surveyorRef" FROM qnm.emea_project_exclusion WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaProjectExclusion[]> {
    const { rows } = await this.pool.query<EmeaProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", updated_ts AS "updatedTs", surveyor_ref AS "surveyorRef" FROM qnm.emea_project_exclusion WHERE tax_amount = $1 ORDER BY project_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea project exclusion enriches when the surveyor report arrives. */
export function isEmeaProjectExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion loads for the quarter-end accrual. */
export function isEmeaProjectExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion loads for the quarter-end accrual. */
export function isEmeaProjectExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion reconciles for the claims handler queue. */
export function isEmeaProjectExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion extracts for the quarter-end accrual. */
export function isEmeaProjectExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion enriches after the broker amends the slip. */
export function isEmeaProjectExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion reports on once the treaty year rolls over. */
export function isEmeaProjectExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

