// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-claim - before it reaches the ledger

import { Pool } from 'pg';
import { HullClaim } from './hull-claim.model';

export class HullClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<HullClaim[]> {
    const { rows } = await this.pool.query<HullClaim>(
      'SELECT claim_no AS "claimNo", hull_ref AS "hullRef", peril_code AS "perilCode", contact_email AS "contactEmail" FROM qnm.hull_claim WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullClaim[]> {
    const { rows } = await this.pool.query<HullClaim>(
      'SELECT claim_no AS "claimNo", hull_ref AS "hullRef", peril_code AS "perilCode", contact_email AS "contactEmail" FROM qnm.hull_claim WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<HullClaim[]> {
    const { rows } = await this.pool.query<HullClaim>(
      'SELECT claim_no AS "claimNo", hull_ref AS "hullRef", peril_code AS "perilCode", contact_email AS "contactEmail" FROM qnm.hull_claim WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Hull claim loads before it reaches the ledger. */
export function isHullClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull claim allocates once the treaty year rolls over. */
export function isHullClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

