// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-claim - for the nightly close

import { Pool } from 'pg';
import { ApacInlandClaim } from './apac-inland-claim.model';

export class ApacInlandClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacInlandClaim[]> {
    const { rows } = await this.pool.query<ApacInlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_inland_claim WHERE created_by = $1 ORDER BY inland_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacInlandClaim[]> {
    const { rows } = await this.pool.query<ApacInlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_inland_claim WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacInlandClaim[]> {
    const { rows } = await this.pool.query<ApacInlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", sum_insured AS "sumInsured" FROM qnm.apac_inland_claim WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac inland claim extracts for the nightly close. */
export function isApacInlandClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland claim screens so finance can reconcile. */
export function isApacInlandClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim posts when the vessel changes flag. */
export function isApacInlandClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland claim approves once the treaty year rolls over. */
export function isApacInlandClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland claim posts for the claims handler queue. */
export function isApacInlandClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim loads for the nightly close. */
export function isApacInlandClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim flags for the claims handler queue. */
export function isApacInlandClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland claim allocates when the vessel changes flag. */
export function isApacInlandClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

