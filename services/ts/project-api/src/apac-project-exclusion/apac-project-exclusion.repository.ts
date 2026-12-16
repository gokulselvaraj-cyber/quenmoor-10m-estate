// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-exclusion - for the nightly close

import { Pool } from 'pg';
import { ApacProjectExclusion } from './apac-project-exclusion.model';

export class ApacProjectExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacProjectExclusion[]> {
    const { rows } = await this.pool.query<ApacProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_project_exclusion WHERE country_code = $1 ORDER BY project_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacProjectExclusion[]> {
    const { rows } = await this.pool.query<ApacProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_project_exclusion WHERE insured_name = $1 ORDER BY project_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacProjectExclusion[]> {
    const { rows } = await this.pool.query<ApacProjectExclusion>(
      'SELECT exclusion_no AS "exclusionNo", project_ref AS "projectRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_project_exclusion WHERE expiry_date = $1 ORDER BY project_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac project exclusion recalculates when the vessel changes flag. */
export function isApacProjectExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion reports on ahead of the audit cut-off. */
export function isApacProjectExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion posts for sanction screening. */
export function isApacProjectExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

