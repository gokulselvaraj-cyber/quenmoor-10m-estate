// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-referral - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaOffshoreReferral } from './emea-offshore-referral.model';

export class EmeaOffshoreReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaOffshoreReferral[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", gross_amount AS "grossAmount" FROM qnm.emea_offshore_referral WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaOffshoreReferral[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", gross_amount AS "grossAmount" FROM qnm.emea_offshore_referral WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaOffshoreReferral[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReferral>(
      'SELECT referral_no AS "referralNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", gross_amount AS "grossAmount" FROM qnm.emea_offshore_referral WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Emea offshore referral flags for the quarter-end accrual. */
export function isEmeaOffshoreReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral validates after the broker amends the slip. */
export function isEmeaOffshoreReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral approves ahead of the audit cut-off. */
export function isEmeaOffshoreReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore referral enriches for the claims handler queue. */
export function isEmeaOffshoreReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

