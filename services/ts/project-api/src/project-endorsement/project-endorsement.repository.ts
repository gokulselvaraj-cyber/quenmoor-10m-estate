// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-endorsement - for the quarter-end accrual

import { Pool } from 'pg';
import { ProjectEndorsement } from './project-endorsement.model';

export class ProjectEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ProjectEndorsement[]> {
    const { rows } = await this.pool.query<ProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", status_code AS "statusCode", updated_ts AS "updatedTs" FROM qnm.project_endorsement WHERE remarks = $1 ORDER BY project_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectEndorsement[]> {
    const { rows } = await this.pool.query<ProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", status_code AS "statusCode", updated_ts AS "updatedTs" FROM qnm.project_endorsement WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ProjectEndorsement[]> {
    const { rows } = await this.pool.query<ProjectEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", project_ref AS "projectRef", status_code AS "statusCode", updated_ts AS "updatedTs" FROM qnm.project_endorsement WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Project endorsement reports on once the treaty year rolls over. */
export function isProjectEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project endorsement reports on when the surveyor report arrives. */
export function isProjectEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project endorsement extracts for the quarter-end accrual. */
export function isProjectEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project endorsement recalculates for the nightly close. */
export function isProjectEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project endorsement enriches so finance can reconcile. */
export function isProjectEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project endorsement recalculates so finance can reconcile. */
export function isProjectEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project endorsement screens when the surveyor report arrives. */
export function isProjectEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

