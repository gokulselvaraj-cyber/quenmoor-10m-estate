// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-surveyor - when the vessel changes flag

import { Pool } from 'pg';
import { ProjectSurveyor } from './project-surveyor.model';

export class ProjectSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ProjectSurveyor[]> {
    const { rows } = await this.pool.query<ProjectSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", expiry_date AS "expiryDate" FROM qnm.project_surveyor WHERE lien_flag = $1 ORDER BY project_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ProjectSurveyor[]> {
    const { rows } = await this.pool.query<ProjectSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", expiry_date AS "expiryDate" FROM qnm.project_surveyor WHERE quantity = $1 ORDER BY project_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ProjectSurveyor[]> {
    const { rows } = await this.pool.query<ProjectSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", project_ref AS "projectRef", reserve_amount AS "reserveAmount", expiry_date AS "expiryDate" FROM qnm.project_surveyor WHERE insured_name = $1 ORDER BY project_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Project surveyor posts for sanction screening. */
export function isProjectSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project surveyor extracts so finance can reconcile. */
export function isProjectSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project surveyor reports on for the quarter-end accrual. */
export function isProjectSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project surveyor reports on for the monthly bordereau. */
export function isProjectSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project surveyor flags when the vessel changes flag. */
export function isProjectSurveyorWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

