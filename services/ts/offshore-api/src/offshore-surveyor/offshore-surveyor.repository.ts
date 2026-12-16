// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-surveyor - when the surveyor report arrives

import { Pool } from 'pg';
import { OffshoreSurveyor } from './offshore-surveyor.model';

export class OffshoreSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<OffshoreSurveyor[]> {
    const { rows } = await this.pool.query<OffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", container_count AS "containerCount" FROM qnm.offshore_surveyor WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<OffshoreSurveyor[]> {
    const { rows } = await this.pool.query<OffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", container_count AS "containerCount" FROM qnm.offshore_surveyor WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<OffshoreSurveyor[]> {
    const { rows } = await this.pool.query<OffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", container_count AS "containerCount" FROM qnm.offshore_surveyor WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Offshore surveyor reports on after the broker amends the slip. */
export function isOffshoreSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor flags for the nightly close. */
export function isOffshoreSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor screens once the treaty year rolls over. */
export function isOffshoreSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor reconciles for the quarter-end accrual. */
export function isOffshoreSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor posts for the monthly bordereau. */
export function isOffshoreSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore surveyor posts after the broker amends the slip. */
export function isOffshoreSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore surveyor allocates so finance can reconcile. */
export function isOffshoreSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

