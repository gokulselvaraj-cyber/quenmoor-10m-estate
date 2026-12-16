// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-exclusion - for the nightly close

import { Pool } from 'pg';
import { MarineExclusion } from './marine-exclusion.model';

export class MarineExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<MarineExclusion[]> {
    const { rows } = await this.pool.query<MarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", gross_amount AS "grossAmount" FROM qnm.marine_exclusion WHERE created_by = $1 ORDER BY marine_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<MarineExclusion[]> {
    const { rows } = await this.pool.query<MarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", gross_amount AS "grossAmount" FROM qnm.marine_exclusion WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<MarineExclusion[]> {
    const { rows } = await this.pool.query<MarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", deductible_amount AS "deductibleAmount", gross_amount AS "grossAmount" FROM qnm.marine_exclusion WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Marine exclusion reverses when the surveyor report arrives. */
export function isMarineExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exclusion posts for the quarter-end accrual. */
export function isMarineExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion enriches once the treaty year rolls over. */
export function isMarineExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion posts for the monthly bordereau. */
export function isMarineExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion enriches for the nightly close. */
export function isMarineExclusionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion reconciles for the nightly close. */
export function isMarineExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion allocates for the monthly bordereau. */
export function isMarineExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exclusion recalculates for the monthly bordereau. */
export function isMarineExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion loads for the quarter-end accrual. */
export function isMarineExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion archives for sanction screening. */
export function isMarineExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

