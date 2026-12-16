// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-surveyor - for sanction screening

import { Pool } from 'pg';
import { EmeaOffshoreSurveyor } from './emea-offshore-surveyor.model';

export class EmeaOffshoreSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaOffshoreSurveyor[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", updated_ts AS "updatedTs" FROM qnm.emea_offshore_surveyor WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreSurveyor[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", updated_ts AS "updatedTs" FROM qnm.emea_offshore_surveyor WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaOffshoreSurveyor[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", updated_ts AS "updatedTs" FROM qnm.emea_offshore_surveyor WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea offshore surveyor posts ahead of the audit cut-off. */
export function isEmeaOffshoreSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor enriches for the nightly close. */
export function isEmeaOffshoreSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore surveyor reverses when the surveyor report arrives. */
export function isEmeaOffshoreSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

