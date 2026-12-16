// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-policy - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaProjectPolicy } from './emea-project-policy.model';

export class EmeaProjectPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaProjectPolicy[]> {
    const { rows } = await this.pool.query<EmeaProjectPolicy>(
      'SELECT policy_no AS "policyNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.emea_project_policy WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaProjectPolicy[]> {
    const { rows } = await this.pool.query<EmeaProjectPolicy>(
      'SELECT policy_no AS "policyNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.emea_project_policy WHERE country_code = $1 ORDER BY project_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPolicyNo(policyNo: string): Promise<EmeaProjectPolicy[]> {
    const { rows } = await this.pool.query<EmeaProjectPolicy>(
      'SELECT policy_no AS "policyNo", project_ref AS "projectRef", created_ts AS "createdTs", line_count AS "lineCount" FROM qnm.emea_project_policy WHERE policy_no = $1 ORDER BY project_ref LIMIT 500',
      [policyNo],
    );
    return rows;
  }

}

/** Emea project policy flags after the broker amends the slip. */
export function isEmeaProjectPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy validates for the quarter-end accrual. */
export function isEmeaProjectPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project policy flags before it reaches the ledger. */
export function isEmeaProjectPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy extracts for sanction screening. */
export function isEmeaProjectPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project policy loads when the surveyor report arrives. */
export function isEmeaProjectPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project policy allocates for the claims handler queue. */
export function isEmeaProjectPolicyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy validates after the broker amends the slip. */
export function isEmeaProjectPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project policy re-rates ahead of the audit cut-off. */
export function isEmeaProjectPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy loads for the nightly close. */
export function isEmeaProjectPolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy archives when the surveyor report arrives. */
export function isEmeaProjectPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy reverses for the quarter-end accrual. */
export function isEmeaProjectPolicyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project policy enriches before it reaches the ledger. */
export function isEmeaProjectPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project policy reverses for the monthly bordereau. */
export function isEmeaProjectPolicyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

