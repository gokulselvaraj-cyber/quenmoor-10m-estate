// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-policy - for sanction screening

import { Pool } from 'pg';
import { InlandPolicy } from './inland-policy.model';

export class InlandPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<InlandPolicy[]> {
    const { rows } = await this.pool.query<InlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.inland_policy WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByPolicyNo(policyNo: string): Promise<InlandPolicy[]> {
    const { rows } = await this.pool.query<InlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.inland_policy WHERE policy_no = $1 ORDER BY inland_ref LIMIT 500',
      [policyNo],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<InlandPolicy[]> {
    const { rows } = await this.pool.query<InlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.inland_policy WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Inland policy reports on before it reaches the ledger. */
export function isInlandPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland policy screens after the broker amends the slip. */
export function isInlandPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland policy flags so finance can reconcile. */
export function isInlandPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy re-rates after the broker amends the slip. */
export function isInlandPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy validates ahead of the audit cut-off. */
export function isInlandPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy re-rates for the claims handler queue. */
export function isInlandPolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland policy screens so finance can reconcile. */
export function isInlandPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland policy archives when the surveyor report arrives. */
export function isInlandPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland policy flags after the broker amends the slip. */
export function isInlandPolicyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

