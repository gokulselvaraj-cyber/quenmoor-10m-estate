// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-policy - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshorePolicy } from './emea-offshore-policy.model';

export class EmeaOffshorePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaOffshorePolicy[]> {
    const { rows } = await this.pool.query<EmeaOffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", quantity AS "quantity", deductible_amount AS "deductibleAmount" FROM qnm.emea_offshore_policy WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaOffshorePolicy[]> {
    const { rows } = await this.pool.query<EmeaOffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", quantity AS "quantity", deductible_amount AS "deductibleAmount" FROM qnm.emea_offshore_policy WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaOffshorePolicy[]> {
    const { rows } = await this.pool.query<EmeaOffshorePolicy>(
      'SELECT policy_no AS "policyNo", offshore_ref AS "offshoreRef", quantity AS "quantity", deductible_amount AS "deductibleAmount" FROM qnm.emea_offshore_policy WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea offshore policy reverses so finance can reconcile. */
export function isEmeaOffshorePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads when the surveyor report arrives. */
export function isEmeaOffshorePolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy reverses before it reaches the ledger. */
export function isEmeaOffshorePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore policy recalculates for the nightly close. */
export function isEmeaOffshorePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy extracts after the broker amends the slip. */
export function isEmeaOffshorePolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads when the vessel changes flag. */
export function isEmeaOffshorePolicyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

