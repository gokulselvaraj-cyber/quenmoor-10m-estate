// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-policy - for the monthly bordereau

import { Pool } from 'pg';
import { ApacOffshorePolicy } from './apac-offshore-policy.model';

export class ApacOffshorePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacOffshorePolicy[]> {
    const { rows } = await this.pool.query<ApacOffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.apac_offshore_policy WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacOffshorePolicy[]> {
    const { rows } = await this.pool.query<ApacOffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.apac_offshore_policy WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacOffshorePolicy[]> {
    const { rows } = await this.pool.query<ApacOffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.apac_offshore_policy WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac offshore policy screens when the surveyor report arrives. */
export function isApacOffshorePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy recalculates for the nightly close. */
export function isApacOffshorePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore policy loads after the broker amends the slip. */
export function isApacOffshorePolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore policy approves so finance can reconcile. */
export function isApacOffshorePolicyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy posts when the vessel changes flag. */
export function isApacOffshorePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy validates after the broker amends the slip. */
export function isApacOffshorePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

