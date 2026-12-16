// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-exclusion - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacMarineExclusion } from './apac-marine-exclusion.model';

export class ApacMarineExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacMarineExclusion[]> {
    const { rows } = await this.pool.query<ApacMarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.apac_marine_exclusion WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacMarineExclusion[]> {
    const { rows } = await this.pool.query<ApacMarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.apac_marine_exclusion WHERE contact_email = $1 ORDER BY marine_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacMarineExclusion[]> {
    const { rows } = await this.pool.query<ApacMarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", approved_flag AS "approvedFlag" FROM qnm.apac_marine_exclusion WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac marine exclusion screens for the monthly bordereau. */
export function isApacMarineExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion validates for the quarter-end accrual. */
export function isApacMarineExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion validates ahead of the audit cut-off. */
export function isApacMarineExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion reconciles for the monthly bordereau. */
export function isApacMarineExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion screens for the monthly bordereau. */
export function isApacMarineExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

