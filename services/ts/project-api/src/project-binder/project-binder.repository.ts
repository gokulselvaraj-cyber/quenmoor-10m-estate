// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-binder - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectBinder } from './project-binder.model';

export class ProjectBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ProjectBinder[]> {
    const { rows } = await this.pool.query<ProjectBinder>(
      'SELECT binder_no AS "binderNo", project_ref AS "projectRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.project_binder WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ProjectBinder[]> {
    const { rows } = await this.pool.query<ProjectBinder>(
      'SELECT binder_no AS "binderNo", project_ref AS "projectRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.project_binder WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByBinderNo(binderNo: string): Promise<ProjectBinder[]> {
    const { rows } = await this.pool.query<ProjectBinder>(
      'SELECT binder_no AS "binderNo", project_ref AS "projectRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.project_binder WHERE binder_no = $1 ORDER BY project_ref LIMIT 100',
      [binderNo],
    );
    return rows;
  }

}

/** Project binder reconciles for the nightly close. */
export function isProjectBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project binder archives after the broker amends the slip. */
export function isProjectBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project binder loads so finance can reconcile. */
export function isProjectBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project binder re-rates for the nightly close. */
export function isProjectBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

