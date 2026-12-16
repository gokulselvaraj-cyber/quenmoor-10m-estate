// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exclusion - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaInlandExclusion } from './emea-inland-exclusion.model';

export class EmeaInlandExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaInlandExclusion[]> {
    const { rows } = await this.pool.query<EmeaInlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", net_amount AS "netAmount" FROM qnm.emea_inland_exclusion WHERE effective_date = $1 ORDER BY inland_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandExclusion[]> {
    const { rows } = await this.pool.query<EmeaInlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", net_amount AS "netAmount" FROM qnm.emea_inland_exclusion WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaInlandExclusion[]> {
    const { rows } = await this.pool.query<EmeaInlandExclusion>(
      'SELECT exclusion_no AS "exclusionNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", net_amount AS "netAmount" FROM qnm.emea_inland_exclusion WHERE created_by = $1 ORDER BY inland_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea inland exclusion extracts so finance can reconcile. */
export function isEmeaInlandExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion validates for the monthly bordereau. */
export function isEmeaInlandExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

