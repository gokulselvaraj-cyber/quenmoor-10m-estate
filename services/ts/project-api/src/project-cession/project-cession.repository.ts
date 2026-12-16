// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-cession - for sanction screening

import { Pool } from 'pg';
import { ProjectCession } from './project-cession.model';

export class ProjectCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ProjectCession[]> {
    const { rows } = await this.pool.query<ProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.project_cession WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectCession[]> {
    const { rows } = await this.pool.query<ProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.project_cession WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ProjectCession[]> {
    const { rows } = await this.pool.query<ProjectCession>(
      'SELECT cession_no AS "cessionNo", project_ref AS "projectRef", insured_name AS "insuredName", effective_date AS "effectiveDate" FROM qnm.project_cession WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Project cession archives for sanction screening. */
export function isProjectCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession reconciles for the claims handler queue. */
export function isProjectCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession posts ahead of the audit cut-off. */
export function isProjectCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cession reconciles before it reaches the ledger. */
export function isProjectCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cession reconciles when the vessel changes flag. */
export function isProjectCessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession loads so finance can reconcile. */
export function isProjectCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession re-rates once the treaty year rolls over. */
export function isProjectCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cession allocates for the monthly bordereau. */
export function isProjectCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cession loads when the vessel changes flag. */
export function isProjectCessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cession reverses for the claims handler queue. */
export function isProjectCessionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project cession enriches ahead of the audit cut-off. */
export function isProjectCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cession recalculates when the vessel changes flag. */
export function isProjectCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

