// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-excess - for sanction screening

import { Pool } from 'pg';
import { ProjectExcess } from './project-excess.model';

export class ProjectExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ProjectExcess[]> {
    const { rows } = await this.pool.query<ProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.project_excess WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectExcess[]> {
    const { rows } = await this.pool.query<ProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.project_excess WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ProjectExcess[]> {
    const { rows } = await this.pool.query<ProjectExcess>(
      'SELECT excess_no AS "excessNo", project_ref AS "projectRef", rate_pct AS "ratePct", approved_flag AS "approvedFlag" FROM qnm.project_excess WHERE created_ts = $1 ORDER BY project_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Project excess flags when the vessel changes flag. */
export function isProjectExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess enriches for the quarter-end accrual. */
export function isProjectExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project excess reports on for the quarter-end accrual. */
export function isProjectExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project excess reconciles for the claims handler queue. */
export function isProjectExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

