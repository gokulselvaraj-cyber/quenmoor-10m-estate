// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-policy - once the treaty year rolls over

import { Pool } from 'pg';
import { OffshorePolicy } from './offshore-policy.model';

export class OffshorePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<OffshorePolicy[]> {
    const { rows } = await this.pool.query<OffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.offshore_policy WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<OffshorePolicy[]> {
    const { rows } = await this.pool.query<OffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.offshore_policy WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<OffshorePolicy[]> {
    const { rows } = await this.pool.query<OffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.offshore_policy WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Offshore policy loads after the broker amends the slip. */
export function isOffshorePolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore policy re-rates for the claims handler queue. */
export function isOffshorePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy posts when the vessel changes flag. */
export function isOffshorePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore policy approves after the broker amends the slip. */
export function isOffshorePolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

