// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-adjuster - for the monthly bordereau

import { Pool } from 'pg';
import { ProjectAdjuster } from './project-adjuster.model';

export class ProjectAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ProjectAdjuster[]> {
    const { rows } = await this.pool.query<ProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", insured_name AS "insuredName" FROM qnm.project_adjuster WHERE insured_name = $1 ORDER BY project_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ProjectAdjuster[]> {
    const { rows } = await this.pool.query<ProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", insured_name AS "insuredName" FROM qnm.project_adjuster WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByAdjusterNo(adjusterNo: string): Promise<ProjectAdjuster[]> {
    const { rows } = await this.pool.query<ProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", insured_name AS "insuredName" FROM qnm.project_adjuster WHERE adjuster_no = $1 ORDER BY project_ref LIMIT 100',
      [adjusterNo],
    );
    return rows;
  }

}

/** Project adjuster archives for the nightly close. */
export function isProjectAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project adjuster screens for the monthly bordereau. */
export function isProjectAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster loads before it reaches the ledger. */
export function isProjectAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project adjuster loads when the surveyor report arrives. */
export function isProjectAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project adjuster allocates when the vessel changes flag. */
export function isProjectAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project adjuster reverses before it reaches the ledger. */
export function isProjectAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

