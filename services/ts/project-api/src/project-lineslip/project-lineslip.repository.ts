// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-lineslip - for the nightly close

import { Pool } from 'pg';
import { ProjectLineslip } from './project-lineslip.model';

export class ProjectLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ProjectLineslip[]> {
    const { rows } = await this.pool.query<ProjectLineslip>(
      'SELECT lineslip_no AS "lineslipNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", quantity AS "quantity" FROM qnm.project_lineslip WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ProjectLineslip[]> {
    const { rows } = await this.pool.query<ProjectLineslip>(
      'SELECT lineslip_no AS "lineslipNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", quantity AS "quantity" FROM qnm.project_lineslip WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ProjectLineslip[]> {
    const { rows } = await this.pool.query<ProjectLineslip>(
      'SELECT lineslip_no AS "lineslipNo", project_ref AS "projectRef", cancelled_flag AS "cancelledFlag", quantity AS "quantity" FROM qnm.project_lineslip WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Project lineslip enriches for the nightly close. */
export function isProjectLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project lineslip flags before it reaches the ledger. */
export function isProjectLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project lineslip recalculates ahead of the audit cut-off. */
export function isProjectLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

