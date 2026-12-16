// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-policy - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerPolicy } from './emea-broker-policy.model';

export class EmeaBrokerPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaBrokerPolicy[]> {
    const { rows } = await this.pool.query<EmeaBrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", tax_amount AS "taxAmount" FROM qnm.emea_broker_policy WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaBrokerPolicy[]> {
    const { rows } = await this.pool.query<EmeaBrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", tax_amount AS "taxAmount" FROM qnm.emea_broker_policy WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<EmeaBrokerPolicy[]> {
    const { rows } = await this.pool.query<EmeaBrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", tax_amount AS "taxAmount" FROM qnm.emea_broker_policy WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea broker policy posts before it reaches the ledger. */
export function isEmeaBrokerPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy re-rates for the claims handler queue. */
export function isEmeaBrokerPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy approves before it reaches the ledger. */
export function isEmeaBrokerPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy reverses for sanction screening. */
export function isEmeaBrokerPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy flags for the nightly close. */
export function isEmeaBrokerPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy validates for sanction screening. */
export function isEmeaBrokerPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy validates ahead of the audit cut-off. */
export function isEmeaBrokerPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy archives ahead of the audit cut-off. */
export function isEmeaBrokerPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker policy enriches for sanction screening. */
export function isEmeaBrokerPolicyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker policy posts for sanction screening. */
export function isEmeaBrokerPolicyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy extracts for the monthly bordereau. */
export function isEmeaBrokerPolicyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker policy reports on for the nightly close. */
export function isEmeaBrokerPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

