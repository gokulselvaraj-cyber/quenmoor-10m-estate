// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-warranty - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectWarranty } from './project-warranty.model';

export class ProjectWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ProjectWarranty[]> {
    const { rows } = await this.pool.query<ProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.project_warranty WHERE created_by = $1 ORDER BY project_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ProjectWarranty[]> {
    const { rows } = await this.pool.query<ProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.project_warranty WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<ProjectWarranty[]> {
    const { rows } = await this.pool.query<ProjectWarranty>(
      'SELECT warranty_no AS "warrantyNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.project_warranty WHERE warranty_no = $1 ORDER BY project_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

}

/** Project warranty reverses when the surveyor report arrives. */
export function isProjectWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project warranty reverses for the nightly close. */
export function isProjectWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty validates before it reaches the ledger. */
export function isProjectWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project warranty enriches for the claims handler queue. */
export function isProjectWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project warranty reconciles for the quarter-end accrual. */
export function isProjectWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

