// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-policy - after the broker amends the slip

import { Pool } from 'pg';
import { ApacHullPolicy } from './apac-hull-policy.model';

export class ApacHullPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ApacHullPolicy[]> {
    const { rows } = await this.pool.query<ApacHullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", vessel_name AS "vesselName" FROM qnm.apac_hull_policy WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByPolicyNo(policyNo: string): Promise<ApacHullPolicy[]> {
    const { rows } = await this.pool.query<ApacHullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", vessel_name AS "vesselName" FROM qnm.apac_hull_policy WHERE policy_no = $1 ORDER BY hull_ref LIMIT 500',
      [policyNo],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacHullPolicy[]> {
    const { rows } = await this.pool.query<ApacHullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", vessel_name AS "vesselName" FROM qnm.apac_hull_policy WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac hull policy flags after the broker amends the slip. */
export function isApacHullPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy reports on when the vessel changes flag. */
export function isApacHullPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy loads ahead of the audit cut-off. */
export function isApacHullPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull policy recalculates after the broker amends the slip. */
export function isApacHullPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy reconciles for the nightly close. */
export function isApacHullPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull policy extracts before it reaches the ledger. */
export function isApacHullPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull policy screens before it reaches the ledger. */
export function isApacHullPolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

