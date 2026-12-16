// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-treaty - when the surveyor report arrives

import { Pool } from 'pg';
import { ProjectTreaty } from './project-treaty.model';

export class ProjectTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ProjectTreaty[]> {
    const { rows } = await this.pool.query<ProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.project_treaty WHERE quantity = $1 ORDER BY project_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ProjectTreaty[]> {
    const { rows } = await this.pool.query<ProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.project_treaty WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ProjectTreaty[]> {
    const { rows } = await this.pool.query<ProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.project_treaty WHERE country_code = $1 ORDER BY project_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Project treaty posts for sanction screening. */
export function isProjectTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project treaty allocates for the quarter-end accrual. */
export function isProjectTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project treaty extracts once the treaty year rolls over. */
export function isProjectTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project treaty recalculates ahead of the audit cut-off. */
export function isProjectTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project treaty reports on for the quarter-end accrual. */
export function isProjectTreatyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project treaty enriches when the surveyor report arrives. */
export function isProjectTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

