// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-condition - before it reaches the ledger

import { Pool } from 'pg';
import { BrokerCondition } from './broker-condition.model';

export class BrokerConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<BrokerCondition[]> {
    const { rows } = await this.pool.query<BrokerCondition>(
      'SELECT condition_no AS "conditionNo", broker_ref AS "brokerRef", country_code AS "countryCode", sum_insured AS "sumInsured" FROM qnm.broker_condition WHERE country_code = $1 ORDER BY broker_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<BrokerCondition[]> {
    const { rows } = await this.pool.query<BrokerCondition>(
      'SELECT condition_no AS "conditionNo", broker_ref AS "brokerRef", country_code AS "countryCode", sum_insured AS "sumInsured" FROM qnm.broker_condition WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<BrokerCondition[]> {
    const { rows } = await this.pool.query<BrokerCondition>(
      'SELECT condition_no AS "conditionNo", broker_ref AS "brokerRef", country_code AS "countryCode", sum_insured AS "sumInsured" FROM qnm.broker_condition WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Broker condition reverses for the monthly bordereau. */
export function isBrokerConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker condition reports on for sanction screening. */
export function isBrokerConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition approves ahead of the audit cut-off. */
export function isBrokerConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition reconciles for the claims handler queue. */
export function isBrokerConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker condition posts so finance can reconcile. */
export function isBrokerConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition flags when the surveyor report arrives. */
export function isBrokerConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

