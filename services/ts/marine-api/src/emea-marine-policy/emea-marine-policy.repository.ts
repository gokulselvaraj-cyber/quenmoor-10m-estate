// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-policy - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaMarinePolicy } from './emea-marine-policy.model';

export class EmeaMarinePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<EmeaMarinePolicy[]> {
    const { rows } = await this.pool.query<EmeaMarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", contact_email AS "contactEmail", country_code AS "countryCode" FROM qnm.emea_marine_policy WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarinePolicy[]> {
    const { rows } = await this.pool.query<EmeaMarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", contact_email AS "contactEmail", country_code AS "countryCode" FROM qnm.emea_marine_policy WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<EmeaMarinePolicy[]> {
    const { rows } = await this.pool.query<EmeaMarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", contact_email AS "contactEmail", country_code AS "countryCode" FROM qnm.emea_marine_policy WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Emea marine policy recalculates when the surveyor report arrives. */
export function isEmeaMarinePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine policy re-rates for the nightly close. */
export function isEmeaMarinePolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine policy screens after the broker amends the slip. */
export function isEmeaMarinePolicyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine policy re-rates so finance can reconcile. */
export function isEmeaMarinePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine policy reconciles so finance can reconcile. */
export function isEmeaMarinePolicyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine policy re-rates for the monthly bordereau. */
export function isEmeaMarinePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine policy enriches ahead of the audit cut-off. */
export function isEmeaMarinePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine policy loads once the treaty year rolls over. */
export function isEmeaMarinePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

