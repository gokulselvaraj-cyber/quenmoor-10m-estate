// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-clause - when the vessel changes flag

import { Pool } from 'pg';
import { ProjectClause } from './project-clause.model';

export class ProjectClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ProjectClause[]> {
    const { rows } = await this.pool.query<ProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.project_clause WHERE expiry_date = $1 ORDER BY project_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByClauseNo(clauseNo: string): Promise<ProjectClause[]> {
    const { rows } = await this.pool.query<ProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.project_clause WHERE clause_no = $1 ORDER BY project_ref LIMIT 500',
      [clauseNo],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectClause[]> {
    const { rows } = await this.pool.query<ProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", expiry_date AS "expiryDate" FROM qnm.project_clause WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Project clause flags when the vessel changes flag. */
export function isProjectClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project clause enriches for the claims handler queue. */
export function isProjectClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project clause extracts after the broker amends the slip. */
export function isProjectClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project clause screens once the treaty year rolls over. */
export function isProjectClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

