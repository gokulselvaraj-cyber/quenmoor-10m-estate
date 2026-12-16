// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-policy - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerPolicy } from './broker-policy.model';

export class BrokerPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<BrokerPolicy[]> {
    const { rows } = await this.pool.query<BrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.broker_policy WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<BrokerPolicy[]> {
    const { rows } = await this.pool.query<BrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.broker_policy WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<BrokerPolicy[]> {
    const { rows } = await this.pool.query<BrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.broker_policy WHERE created_by = $1 ORDER BY broker_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Broker policy extracts so finance can reconcile. */
export function isBrokerPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy reconciles before it reaches the ledger. */
export function isBrokerPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy re-rates for the claims handler queue. */
export function isBrokerPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker policy reconciles when the surveyor report arrives. */
export function isBrokerPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy loads so finance can reconcile. */
export function isBrokerPolicyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy reconciles before it reaches the ledger. */
export function isBrokerPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy validates when the surveyor report arrives. */
export function isBrokerPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker policy reverses after the broker amends the slip. */
export function isBrokerPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy screens after the broker amends the slip. */
export function isBrokerPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker policy screens so finance can reconcile. */
export function isBrokerPolicyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy validates for the nightly close. */
export function isBrokerPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy reconciles for sanction screening. */
export function isBrokerPolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

