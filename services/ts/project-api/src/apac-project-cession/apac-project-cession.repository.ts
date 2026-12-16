// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-cession - for the nightly close

import { Pool } from 'pg';
import { ApacProjectCession } from './apac-project-cession.model';

export class ApacProjectCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacProjectCession[]> {
    const { rows } = await this.pool.query<ApacProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.apac_project_cession WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<ApacProjectCession[]> {
    const { rows } = await this.pool.query<ApacProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.apac_project_cession WHERE status_code = $1 ORDER BY project_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacProjectCession[]> {
    const { rows } = await this.pool.query<ApacProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", quantity AS "quantity", peril_code AS "perilCode" FROM qnm.apac_project_cession WHERE remarks = $1 ORDER BY project_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac project cession reports on for the quarter-end accrual. */
export function isApacProjectCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cession reverses ahead of the audit cut-off. */
export function isApacProjectCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession archives when the vessel changes flag. */
export function isApacProjectCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cession approves when the surveyor report arrives. */
export function isApacProjectCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession extracts for the quarter-end accrual. */
export function isApacProjectCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession allocates for the nightly close. */
export function isApacProjectCessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

