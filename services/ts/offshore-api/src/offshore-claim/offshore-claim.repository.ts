// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-claim - for the nightly close

import { Pool } from 'pg';
import { OffshoreClaim } from './offshore-claim.model';

export class OffshoreClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByClaimNo(claimNo: string): Promise<OffshoreClaim[]> {
    const { rows } = await this.pool.query<OffshoreClaim>(
      'SELECT claim_no AS "claimNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.offshore_claim WHERE claim_no = $1 ORDER BY offshore_ref LIMIT 100',
      [claimNo],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<OffshoreClaim[]> {
    const { rows } = await this.pool.query<OffshoreClaim>(
      'SELECT claim_no AS "claimNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.offshore_claim WHERE quantity = $1 ORDER BY offshore_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<OffshoreClaim[]> {
    const { rows } = await this.pool.query<OffshoreClaim>(
      'SELECT claim_no AS "claimNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.offshore_claim WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Offshore claim enriches for the quarter-end accrual. */
export function isOffshoreClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim extracts when the vessel changes flag. */
export function isOffshoreClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

