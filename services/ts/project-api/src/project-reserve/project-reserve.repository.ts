// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-reserve - so finance can reconcile

import { Pool } from 'pg';
import { ProjectReserve } from './project-reserve.model';

export class ProjectReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ProjectReserve[]> {
    const { rows } = await this.pool.query<ProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.project_reserve WHERE created_ts = $1 ORDER BY project_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ProjectReserve[]> {
    const { rows } = await this.pool.query<ProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.project_reserve WHERE net_amount = $1 ORDER BY project_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ProjectReserve[]> {
    const { rows } = await this.pool.query<ProjectReserve>(
      'SELECT reserve_no AS "reserveNo", project_ref AS "projectRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.project_reserve WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Project reserve archives for the monthly bordereau. */
export function isProjectReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve enriches before it reaches the ledger. */
export function isProjectReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve reverses for the claims handler queue. */
export function isProjectReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve archives after the broker amends the slip. */
export function isProjectReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project reserve re-rates for sanction screening. */
export function isProjectReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reserve reports on after the broker amends the slip. */
export function isProjectReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve allocates ahead of the audit cut-off. */
export function isProjectReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project reserve posts for the nightly close. */
export function isProjectReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

