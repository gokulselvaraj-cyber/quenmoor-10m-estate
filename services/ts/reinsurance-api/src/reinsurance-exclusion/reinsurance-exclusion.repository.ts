// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exclusion - when the surveyor report arrives

import { Pool } from 'pg';
import { ReinsuranceExclusion } from './reinsurance-exclusion.model';

export class ReinsuranceExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ReinsuranceExclusion[]> {
    const { rows } = await this.pool.query<ReinsuranceExclusion>(
      'SELECT exclusion_no AS "exclusionNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.reinsurance_exclusion WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceExclusion[]> {
    const { rows } = await this.pool.query<ReinsuranceExclusion>(
      'SELECT exclusion_no AS "exclusionNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.reinsurance_exclusion WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ReinsuranceExclusion[]> {
    const { rows } = await this.pool.query<ReinsuranceExclusion>(
      'SELECT exclusion_no AS "exclusionNo", reinsurance_ref AS "reinsuranceRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.reinsurance_exclusion WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Reinsurance exclusion extracts before it reaches the ledger. */
export function isReinsuranceExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion allocates for the claims handler queue. */
export function isReinsuranceExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion reconciles when the surveyor report arrives. */
export function isReinsuranceExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion archives after the broker amends the slip. */
export function isReinsuranceExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion reports on once the treaty year rolls over. */
export function isReinsuranceExclusionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion re-rates for the nightly close. */
export function isReinsuranceExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

