// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-policy - when the vessel changes flag

import { Pool } from 'pg';
import { ApacReinsurancePolicy } from './apac-reinsurance-policy.model';

export class ApacReinsurancePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPolicyNo(policyNo: string): Promise<ApacReinsurancePolicy[]> {
    const { rows } = await this.pool.query<ApacReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", priority AS "priority", status_code AS "statusCode" FROM qnm.apac_reinsurance_policy WHERE policy_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [policyNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacReinsurancePolicy[]> {
    const { rows } = await this.pool.query<ApacReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", priority AS "priority", status_code AS "statusCode" FROM qnm.apac_reinsurance_policy WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacReinsurancePolicy[]> {
    const { rows } = await this.pool.query<ApacReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", priority AS "priority", status_code AS "statusCode" FROM qnm.apac_reinsurance_policy WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac reinsurance policy allocates so finance can reconcile. */
export function isApacReinsurancePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy recalculates so finance can reconcile. */
export function isApacReinsurancePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy extracts for the quarter-end accrual. */
export function isApacReinsurancePolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy allocates when the vessel changes flag. */
export function isApacReinsurancePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy recalculates before it reaches the ledger. */
export function isApacReinsurancePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reports on once the treaty year rolls over. */
export function isApacReinsurancePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy recalculates for the claims handler queue. */
export function isApacReinsurancePolicyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

