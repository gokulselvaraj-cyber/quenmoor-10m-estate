// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-retrocession - for the claims handler queue

import { Pool } from 'pg';
import { EmeaProjectRetrocession } from './emea-project-retrocession.model';

export class EmeaProjectRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaProjectRetrocession[]> {
    const { rows } = await this.pool.query<EmeaProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_project_retrocession WHERE net_amount = $1 ORDER BY project_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByRetrocessionNo(retrocessionNo: string): Promise<EmeaProjectRetrocession[]> {
    const { rows } = await this.pool.query<EmeaProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_project_retrocession WHERE retrocession_no = $1 ORDER BY project_ref LIMIT 500',
      [retrocessionNo],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectRetrocession[]> {
    const { rows } = await this.pool.query<EmeaProjectRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", project_ref AS "projectRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_project_retrocession WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Emea project retrocession posts once the treaty year rolls over. */
export function isEmeaProjectRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession approves for the monthly bordereau. */
export function isEmeaProjectRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession flags when the surveyor report arrives. */
export function isEmeaProjectRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession enriches for sanction screening. */
export function isEmeaProjectRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession flags for sanction screening. */
export function isEmeaProjectRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

