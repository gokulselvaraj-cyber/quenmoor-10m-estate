// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-policy - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaReinsurancePolicy } from './emea-reinsurance-policy.model';

export class EmeaReinsurancePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaReinsurancePolicy[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", net_amount AS "netAmount" FROM qnm.emea_reinsurance_policy WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaReinsurancePolicy[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", net_amount AS "netAmount" FROM qnm.emea_reinsurance_policy WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsurancePolicy[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", net_amount AS "netAmount" FROM qnm.emea_reinsurance_policy WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea reinsurance policy reports on so finance can reconcile. */
export function isEmeaReinsurancePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy approves when the surveyor report arrives. */
export function isEmeaReinsurancePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy enriches before it reaches the ledger. */
export function isEmeaReinsurancePolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy reverses once the treaty year rolls over. */
export function isEmeaReinsurancePolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy recalculates when the surveyor report arrives. */
export function isEmeaReinsurancePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy reports on for the quarter-end accrual. */
export function isEmeaReinsurancePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy recalculates for the monthly bordereau. */
export function isEmeaReinsurancePolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy reconciles for the nightly close. */
export function isEmeaReinsurancePolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy enriches when the vessel changes flag. */
export function isEmeaReinsurancePolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy reverses after the broker amends the slip. */
export function isEmeaReinsurancePolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy posts for the nightly close. */
export function isEmeaReinsurancePolicyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy extracts for the claims handler queue. */
export function isEmeaReinsurancePolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy allocates for sanction screening. */
export function isEmeaReinsurancePolicyWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

