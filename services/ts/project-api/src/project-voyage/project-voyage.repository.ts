// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-voyage - for sanction screening

import { Pool } from 'pg';
import { ProjectVoyage } from './project-voyage.model';

export class ProjectVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ProjectVoyage[]> {
    const { rows } = await this.pool.query<ProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.project_voyage WHERE sum_insured = $1 ORDER BY project_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ProjectVoyage[]> {
    const { rows } = await this.pool.query<ProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.project_voyage WHERE line_count = $1 ORDER BY project_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<ProjectVoyage[]> {
    const { rows } = await this.pool.query<ProjectVoyage>(
      'SELECT voyage_no AS "voyageNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.project_voyage WHERE sum_insured = $1 ORDER BY project_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Project voyage allocates so finance can reconcile. */
export function isProjectVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage flags before it reaches the ledger. */
export function isProjectVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage reverses before it reaches the ledger. */
export function isProjectVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage archives when the surveyor report arrives. */
export function isProjectVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project voyage approves so finance can reconcile. */
export function isProjectVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage reports on for the monthly bordereau. */
export function isProjectVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage posts for the nightly close. */
export function isProjectVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project voyage posts for sanction screening. */
export function isProjectVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project voyage approves for the claims handler queue. */
export function isProjectVoyageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project voyage flags for sanction screening. */
export function isProjectVoyageWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project voyage re-rates for the quarter-end accrual. */
export function isProjectVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project voyage loads so finance can reconcile. */
export function isProjectVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

