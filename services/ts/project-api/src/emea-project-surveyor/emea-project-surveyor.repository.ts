// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-surveyor - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaProjectSurveyor } from './emea-project-surveyor.model';

export class EmeaProjectSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<EmeaProjectSurveyor[]> {
    const { rows } = await this.pool.query<EmeaProjectSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", status_code AS "statusCode" FROM qnm.emea_project_surveyor WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaProjectSurveyor[]> {
    const { rows } = await this.pool.query<EmeaProjectSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", status_code AS "statusCode" FROM qnm.emea_project_surveyor WHERE status_code = $1 ORDER BY project_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaProjectSurveyor[]> {
    const { rows } = await this.pool.query<EmeaProjectSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", project_ref AS "projectRef", gross_weight_kg AS "grossWeightKg", status_code AS "statusCode" FROM qnm.emea_project_surveyor WHERE line_count = $1 ORDER BY project_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Emea project surveyor loads when the surveyor report arrives. */
export function isEmeaProjectSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor flags for the claims handler queue. */
export function isEmeaProjectSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor allocates before it reaches the ledger. */
export function isEmeaProjectSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor loads when the vessel changes flag. */
export function isEmeaProjectSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor approves so finance can reconcile. */
export function isEmeaProjectSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reconciles when the vessel changes flag. */
export function isEmeaProjectSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor posts so finance can reconcile. */
export function isEmeaProjectSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor loads for the nightly close. */
export function isEmeaProjectSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reverses for the monthly bordereau. */
export function isEmeaProjectSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reports on when the surveyor report arrives. */
export function isEmeaProjectSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor reverses for the quarter-end accrual. */
export function isEmeaProjectSurveyorWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project surveyor validates before it reaches the ledger. */
export function isEmeaProjectSurveyorWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project surveyor recalculates before it reaches the ledger. */
export function isEmeaProjectSurveyorWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project surveyor validates for the monthly bordereau. */
export function isEmeaProjectSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

