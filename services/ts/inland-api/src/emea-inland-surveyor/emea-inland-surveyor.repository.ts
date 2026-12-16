// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-surveyor - for the nightly close

import { Pool } from 'pg';
import { EmeaInlandSurveyor } from './emea-inland-surveyor.model';

export class EmeaInlandSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaInlandSurveyor[]> {
    const { rows } = await this.pool.query<EmeaInlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", created_ts AS "createdTs", peril_code AS "perilCode" FROM qnm.emea_inland_surveyor WHERE line_count = $1 ORDER BY inland_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaInlandSurveyor[]> {
    const { rows } = await this.pool.query<EmeaInlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", created_ts AS "createdTs", peril_code AS "perilCode" FROM qnm.emea_inland_surveyor WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaInlandSurveyor[]> {
    const { rows } = await this.pool.query<EmeaInlandSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", inland_ref AS "inlandRef", created_ts AS "createdTs", peril_code AS "perilCode" FROM qnm.emea_inland_surveyor WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Emea inland surveyor screens for the monthly bordereau. */
export function isEmeaInlandSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor recalculates for the claims handler queue. */
export function isEmeaInlandSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reverses after the broker amends the slip. */
export function isEmeaInlandSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor loads for the nightly close. */
export function isEmeaInlandSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

