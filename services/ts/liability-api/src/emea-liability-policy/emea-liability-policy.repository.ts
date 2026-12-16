// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-policy - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityPolicy } from './emea-liability-policy.model';

export class EmeaLiabilityPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaLiabilityPolicy[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", effective_date AS "effectiveDate" FROM qnm.emea_liability_policy WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaLiabilityPolicy[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", effective_date AS "effectiveDate" FROM qnm.emea_liability_policy WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaLiabilityPolicy[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPolicy>(
      'SELECT policy_no AS "policyNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", effective_date AS "effectiveDate" FROM qnm.emea_liability_policy WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea liability policy extracts ahead of the audit cut-off. */
export function isEmeaLiabilityPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy reverses for sanction screening. */
export function isEmeaLiabilityPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability policy reverses ahead of the audit cut-off. */
export function isEmeaLiabilityPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability policy re-rates when the vessel changes flag. */
export function isEmeaLiabilityPolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy allocates when the surveyor report arrives. */
export function isEmeaLiabilityPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy posts after the broker amends the slip. */
export function isEmeaLiabilityPolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability policy posts for the nightly close. */
export function isEmeaLiabilityPolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy allocates so finance can reconcile. */
export function isEmeaLiabilityPolicyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability policy posts after the broker amends the slip. */
export function isEmeaLiabilityPolicyWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy extracts for the nightly close. */
export function isEmeaLiabilityPolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy archives before it reaches the ledger. */
export function isEmeaLiabilityPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

