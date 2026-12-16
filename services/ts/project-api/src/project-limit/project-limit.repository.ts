// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-limit - so finance can reconcile

import { Pool } from 'pg';
import { ProjectLimit } from './project-limit.model';

export class ProjectLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ProjectLimit[]> {
    const { rows } = await this.pool.query<ProjectLimit>(
      'SELECT limit_no AS "limitNo", project_ref AS "projectRef", line_count AS "lineCount", priority AS "priority" FROM qnm.project_limit WHERE priority = $1 ORDER BY project_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ProjectLimit[]> {
    const { rows } = await this.pool.query<ProjectLimit>(
      'SELECT limit_no AS "limitNo", project_ref AS "projectRef", line_count AS "lineCount", priority AS "priority" FROM qnm.project_limit WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ProjectLimit[]> {
    const { rows } = await this.pool.query<ProjectLimit>(
      'SELECT limit_no AS "limitNo", project_ref AS "projectRef", line_count AS "lineCount", priority AS "priority" FROM qnm.project_limit WHERE net_amount = $1 ORDER BY project_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Project limit re-rates for the monthly bordereau. */
export function isProjectLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project limit allocates when the vessel changes flag. */
export function isProjectLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project limit posts for the nightly close. */
export function isProjectLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project limit extracts after the broker amends the slip. */
export function isProjectLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project limit recalculates after the broker amends the slip. */
export function isProjectLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

