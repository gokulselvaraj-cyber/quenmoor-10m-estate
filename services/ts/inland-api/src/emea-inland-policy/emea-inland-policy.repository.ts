// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-policy - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaInlandPolicy } from './emea-inland-policy.model';

export class EmeaInlandPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaInlandPolicy[]> {
    const { rows } = await this.pool.query<EmeaInlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.emea_inland_policy WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaInlandPolicy[]> {
    const { rows } = await this.pool.query<EmeaInlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.emea_inland_policy WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaInlandPolicy[]> {
    const { rows } = await this.pool.query<EmeaInlandPolicy>(
      'SELECT policy_no AS "policyNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.emea_inland_policy WHERE currency_code = $1 ORDER BY inland_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea inland policy extracts ahead of the audit cut-off. */
export function isEmeaInlandPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy approves before it reaches the ledger. */
export function isEmeaInlandPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy reconciles before it reaches the ledger. */
export function isEmeaInlandPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy screens when the vessel changes flag. */
export function isEmeaInlandPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland policy validates once the treaty year rolls over. */
export function isEmeaInlandPolicyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

