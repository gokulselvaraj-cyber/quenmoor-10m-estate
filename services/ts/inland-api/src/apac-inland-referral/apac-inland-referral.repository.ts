// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-referral - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacInlandReferral } from './apac-inland-referral.model';

export class ApacInlandReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacInlandReferral[]> {
    const { rows } = await this.pool.query<ApacInlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_inland_referral WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacInlandReferral[]> {
    const { rows } = await this.pool.query<ApacInlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_inland_referral WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacInlandReferral[]> {
    const { rows } = await this.pool.query<ApacInlandReferral>(
      'SELECT referral_no AS "referralNo", inland_ref AS "inlandRef", approved_flag AS "approvedFlag", created_ts AS "createdTs" FROM qnm.apac_inland_referral WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac inland referral extracts when the vessel changes flag. */
export function isApacInlandReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral reconciles once the treaty year rolls over. */
export function isApacInlandReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

