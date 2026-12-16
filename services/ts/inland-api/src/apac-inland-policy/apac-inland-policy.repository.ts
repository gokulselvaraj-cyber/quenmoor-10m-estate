// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-policy - for the nightly close

import { Pool } from 'pg';
import { ApacInlandPolicy } from './apac-inland-policy.model';

export class ApacInlandPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacInlandPolicy[]> {
    const { rows } = await this.pool.query<ApacInlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.apac_inland_policy WHERE status_code = $1 ORDER BY inland_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacInlandPolicy[]> {
    const { rows } = await this.pool.query<ApacInlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.apac_inland_policy WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<ApacInlandPolicy[]> {
    const { rows } = await this.pool.query<ApacInlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", container_count AS "containerCount", vessel_name AS "vesselName" FROM qnm.apac_inland_policy WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Apac inland policy recalculates for the nightly close. */
export function isApacInlandPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy reconciles before it reaches the ledger. */
export function isApacInlandPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy reports on for the monthly bordereau. */
export function isApacInlandPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy recalculates before it reaches the ledger. */
export function isApacInlandPolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy flags for sanction screening. */
export function isApacInlandPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy screens for sanction screening. */
export function isApacInlandPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy validates once the treaty year rolls over. */
export function isApacInlandPolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy recalculates so finance can reconcile. */
export function isApacInlandPolicyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy enriches so finance can reconcile. */
export function isApacInlandPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy archives before it reaches the ledger. */
export function isApacInlandPolicyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy recalculates for the quarter-end accrual. */
export function isApacInlandPolicyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

