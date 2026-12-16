// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-policy - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityPolicy } from './liability-policy.model';

export class LiabilityPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityPolicy[]> {
    const { rows } = await this.pool.query<LiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", surveyor_ref AS "surveyorRef" FROM qnm.liability_policy WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<LiabilityPolicy[]> {
    const { rows } = await this.pool.query<LiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", surveyor_ref AS "surveyorRef" FROM qnm.liability_policy WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByPolicyNo(policyNo: string): Promise<LiabilityPolicy[]> {
    const { rows } = await this.pool.query<LiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", surveyor_ref AS "surveyorRef" FROM qnm.liability_policy WHERE policy_no = $1 ORDER BY liability_ref LIMIT 500',
      [policyNo],
    );
    return rows;
  }

}

/** Liability policy re-rates once the treaty year rolls over. */
export function isLiabilityPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy allocates so finance can reconcile. */
export function isLiabilityPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy reconciles for the quarter-end accrual. */
export function isLiabilityPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy flags when the surveyor report arrives. */
export function isLiabilityPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy loads after the broker amends the slip. */
export function isLiabilityPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy approves for sanction screening. */
export function isLiabilityPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy archives for the nightly close. */
export function isLiabilityPolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy allocates before it reaches the ledger. */
export function isLiabilityPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy approves once the treaty year rolls over. */
export function isLiabilityPolicyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy flags for the claims handler queue. */
export function isLiabilityPolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy flags so finance can reconcile. */
export function isLiabilityPolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy archives ahead of the audit cut-off. */
export function isLiabilityPolicyWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

