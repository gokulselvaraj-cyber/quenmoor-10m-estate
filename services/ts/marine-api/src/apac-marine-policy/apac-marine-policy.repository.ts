// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-policy - for the claims handler queue

import { Pool } from 'pg';
import { ApacMarinePolicy } from './apac-marine-policy.model';

export class ApacMarinePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacMarinePolicy[]> {
    const { rows } = await this.pool.query<ApacMarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.apac_marine_policy WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacMarinePolicy[]> {
    const { rows } = await this.pool.query<ApacMarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.apac_marine_policy WHERE line_count = $1 ORDER BY marine_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacMarinePolicy[]> {
    const { rows } = await this.pool.query<ApacMarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", created_by AS "createdBy" FROM qnm.apac_marine_policy WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac marine policy screens when the vessel changes flag. */
export function isApacMarinePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy extracts for the nightly close. */
export function isApacMarinePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy reverses when the vessel changes flag. */
export function isApacMarinePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy reconciles after the broker amends the slip. */
export function isApacMarinePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy re-rates when the surveyor report arrives. */
export function isApacMarinePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy extracts when the surveyor report arrives. */
export function isApacMarinePolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy reconciles for the monthly bordereau. */
export function isApacMarinePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy allocates when the vessel changes flag. */
export function isApacMarinePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy screens for the monthly bordereau. */
export function isApacMarinePolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy loads once the treaty year rolls over. */
export function isApacMarinePolicyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine policy posts for sanction screening. */
export function isApacMarinePolicyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine policy posts for the monthly bordereau. */
export function isApacMarinePolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

