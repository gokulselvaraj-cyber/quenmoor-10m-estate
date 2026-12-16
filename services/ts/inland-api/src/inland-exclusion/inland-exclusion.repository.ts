// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exclusion - once the treaty year rolls over

import { Pool } from 'pg';
import { InlandExclusion } from './inland-exclusion.model';

export class InlandExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<InlandExclusion[]> {
    const { rows } = await this.pool.query<InlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.inland_exclusion WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<InlandExclusion[]> {
    const { rows } = await this.pool.query<InlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.inland_exclusion WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandExclusion[]> {
    const { rows } = await this.pool.query<InlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.inland_exclusion WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Inland exclusion re-rates for sanction screening. */
export function isInlandExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion flags for the monthly bordereau. */
export function isInlandExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

