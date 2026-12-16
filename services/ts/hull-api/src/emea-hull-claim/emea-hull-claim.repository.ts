// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-claim - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaHullClaim } from './emea-hull-claim.model';

export class EmeaHullClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByClaimNo(claimNo: string): Promise<EmeaHullClaim[]> {
    const { rows } = await this.pool.query<EmeaHullClaim>(
      'SELECT claim_no AS "claimNo", hull_ref AS "hullRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_hull_claim WHERE claim_no = $1 ORDER BY hull_ref LIMIT 500',
      [claimNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaHullClaim[]> {
    const { rows } = await this.pool.query<EmeaHullClaim>(
      'SELECT claim_no AS "claimNo", hull_ref AS "hullRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_hull_claim WHERE country_code = $1 ORDER BY hull_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaHullClaim[]> {
    const { rows } = await this.pool.query<EmeaHullClaim>(
      'SELECT claim_no AS "claimNo", hull_ref AS "hullRef", created_ts AS "createdTs", settlement_date AS "settlementDate" FROM qnm.emea_hull_claim WHERE contact_email = $1 ORDER BY hull_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea hull claim flags before it reaches the ledger. */
export function isEmeaHullClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim recalculates when the vessel changes flag. */
export function isEmeaHullClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

