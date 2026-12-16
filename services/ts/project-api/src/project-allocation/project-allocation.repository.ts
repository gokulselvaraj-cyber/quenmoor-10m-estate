// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-allocation - when the surveyor report arrives

import { Pool } from 'pg';
import { ProjectAllocation } from './project-allocation.model';

export class ProjectAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ProjectAllocation[]> {
    const { rows } = await this.pool.query<ProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", updated_ts AS "updatedTs", lien_flag AS "lienFlag" FROM qnm.project_allocation WHERE contact_email = $1 ORDER BY project_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ProjectAllocation[]> {
    const { rows } = await this.pool.query<ProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", updated_ts AS "updatedTs", lien_flag AS "lienFlag" FROM qnm.project_allocation WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByContactEmail2(contactEmail: string): Promise<ProjectAllocation[]> {
    const { rows } = await this.pool.query<ProjectAllocation>(
      'SELECT allocation_no AS "allocationNo", project_ref AS "projectRef", updated_ts AS "updatedTs", lien_flag AS "lienFlag" FROM qnm.project_allocation WHERE contact_email = $1 ORDER BY project_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Project allocation archives ahead of the audit cut-off. */
export function isProjectAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project allocation flags for the quarter-end accrual. */
export function isProjectAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation recalculates once the treaty year rolls over. */
export function isProjectAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation loads ahead of the audit cut-off. */
export function isProjectAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project allocation flags for the quarter-end accrual. */
export function isProjectAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation posts after the broker amends the slip. */
export function isProjectAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation loads for sanction screening. */
export function isProjectAllocationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation validates once the treaty year rolls over. */
export function isProjectAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation posts for the nightly close. */
export function isProjectAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project allocation validates ahead of the audit cut-off. */
export function isProjectAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation archives for the nightly close. */
export function isProjectAllocationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation loads after the broker amends the slip. */
export function isProjectAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

