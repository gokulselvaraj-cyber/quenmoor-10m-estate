// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-policy - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacBrokerPolicy } from './apac-broker-policy.model';

export class ApacBrokerPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerPolicy[]> {
    const { rows } = await this.pool.query<ApacBrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_broker_policy WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacBrokerPolicy[]> {
    const { rows } = await this.pool.query<ApacBrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_broker_policy WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacBrokerPolicy[]> {
    const { rows } = await this.pool.query<ApacBrokerPolicy>(
      'SELECT policy_no AS "policyNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_broker_policy WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac broker policy screens when the surveyor report arrives. */
export function isApacBrokerPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy archives ahead of the audit cut-off. */
export function isApacBrokerPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy allocates for the claims handler queue. */
export function isApacBrokerPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy validates so finance can reconcile. */
export function isApacBrokerPolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker policy archives for the quarter-end accrual. */
export function isApacBrokerPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker policy extracts for the quarter-end accrual. */
export function isApacBrokerPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy reconciles ahead of the audit cut-off. */
export function isApacBrokerPolicyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker policy posts so finance can reconcile. */
export function isApacBrokerPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker policy allocates when the vessel changes flag. */
export function isApacBrokerPolicyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

