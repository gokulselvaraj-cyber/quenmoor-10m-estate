// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-referral - so finance can reconcile

import { Pool } from 'pg';
import { ApacReinsuranceReferral } from './apac-reinsurance-referral.model';

export class ApacReinsuranceReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceReferral[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_reinsurance_referral WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacReinsuranceReferral[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_reinsurance_referral WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacReinsuranceReferral[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReferral>(
      'SELECT referral_no AS "referralNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_reinsurance_referral WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac reinsurance referral recalculates for the claims handler queue. */
export function isApacReinsuranceReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral flags before it reaches the ledger. */
export function isApacReinsuranceReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral posts for the nightly close. */
export function isApacReinsuranceReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral flags for the monthly bordereau. */
export function isApacReinsuranceReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral validates once the treaty year rolls over. */
export function isApacReinsuranceReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral reverses for the nightly close. */
export function isApacReinsuranceReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral recalculates when the vessel changes flag. */
export function isApacReinsuranceReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral approves so finance can reconcile. */
export function isApacReinsuranceReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral recalculates for the quarter-end accrual. */
export function isApacReinsuranceReferralWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

