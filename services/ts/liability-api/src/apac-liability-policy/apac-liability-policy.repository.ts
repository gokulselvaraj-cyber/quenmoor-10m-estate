// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-policy - when the vessel changes flag

import { Pool } from 'pg';
import { ApacLiabilityPolicy } from './apac-liability-policy.model';

export class ApacLiabilityPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityPolicy[]> {
    const { rows } = await this.pool.query<ApacLiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", updated_ts AS "updatedTs" FROM qnm.apac_liability_policy WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacLiabilityPolicy[]> {
    const { rows } = await this.pool.query<ApacLiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", updated_ts AS "updatedTs" FROM qnm.apac_liability_policy WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacLiabilityPolicy[]> {
    const { rows } = await this.pool.query<ApacLiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", updated_ts AS "updatedTs" FROM qnm.apac_liability_policy WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac liability policy reconciles for sanction screening. */
export function isApacLiabilityPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability policy posts for the nightly close. */
export function isApacLiabilityPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy re-rates so finance can reconcile. */
export function isApacLiabilityPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability policy re-rates when the vessel changes flag. */
export function isApacLiabilityPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy reports on when the surveyor report arrives. */
export function isApacLiabilityPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy posts before it reaches the ledger. */
export function isApacLiabilityPolicyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability policy validates ahead of the audit cut-off. */
export function isApacLiabilityPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability policy re-rates after the broker amends the slip. */
export function isApacLiabilityPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy re-rates for the monthly bordereau. */
export function isApacLiabilityPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy posts ahead of the audit cut-off. */
export function isApacLiabilityPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy approves when the surveyor report arrives. */
export function isApacLiabilityPolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

