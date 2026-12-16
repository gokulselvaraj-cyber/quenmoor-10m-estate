// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-renewal - for sanction screening

import { Pool } from 'pg';
import { ProjectRenewal } from './project-renewal.model';

export class ProjectRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ProjectRenewal[]> {
    const { rows } = await this.pool.query<ProjectRenewal>(
      'SELECT renewal_no AS "renewalNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.project_renewal WHERE status_code = $1 ORDER BY project_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<ProjectRenewal[]> {
    const { rows } = await this.pool.query<ProjectRenewal>(
      'SELECT renewal_no AS "renewalNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.project_renewal WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ProjectRenewal[]> {
    const { rows } = await this.pool.query<ProjectRenewal>(
      'SELECT renewal_no AS "renewalNo", project_ref AS "projectRef", approved_flag AS "approvedFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.project_renewal WHERE created_ts = $1 ORDER BY project_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Project renewal archives when the vessel changes flag. */
export function isProjectRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project renewal archives once the treaty year rolls over. */
export function isProjectRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project renewal reports on for the quarter-end accrual. */
export function isProjectRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

