// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-retrocession - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectRetrocession } from './project-retrocession.model';

export class ProjectRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ProjectRetrocession[]> {
    const { rows } = await this.pool.query<ProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.project_retrocession WHERE peril_code = $1 ORDER BY project_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ProjectRetrocession[]> {
    const { rows } = await this.pool.query<ProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.project_retrocession WHERE priority = $1 ORDER BY project_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ProjectRetrocession[]> {
    const { rows } = await this.pool.query<ProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.project_retrocession WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Project retrocession approves when the vessel changes flag. */
export function isProjectRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project retrocession recalculates for the quarter-end accrual. */
export function isProjectRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession reverses so finance can reconcile. */
export function isProjectRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project retrocession re-rates for the claims handler queue. */
export function isProjectRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project retrocession loads ahead of the audit cut-off. */
export function isProjectRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession allocates so finance can reconcile. */
export function isProjectRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession allocates once the treaty year rolls over. */
export function isProjectRetrocessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project retrocession reconciles when the vessel changes flag. */
export function isProjectRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project retrocession reports on for the claims handler queue. */
export function isProjectRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project retrocession posts when the surveyor report arrives. */
export function isProjectRetrocessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

