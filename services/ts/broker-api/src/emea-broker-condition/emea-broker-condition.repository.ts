// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-condition - for sanction screening

import { Pool } from 'pg';
import { EmeaBrokerCondition } from './emea-broker-condition.model';

export class EmeaBrokerConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaBrokerCondition[]> {
    const { rows } = await this.pool.query<EmeaBrokerCondition>(
      'SELECT condition_no AS "conditionNo", broker_ref AS "brokerRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_broker_condition WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaBrokerCondition[]> {
    const { rows } = await this.pool.query<EmeaBrokerCondition>(
      'SELECT condition_no AS "conditionNo", broker_ref AS "brokerRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_broker_condition WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaBrokerCondition[]> {
    const { rows } = await this.pool.query<EmeaBrokerCondition>(
      'SELECT condition_no AS "conditionNo", broker_ref AS "brokerRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_broker_condition WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea broker condition enriches before it reaches the ledger. */
export function isEmeaBrokerConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition loads after the broker amends the slip. */
export function isEmeaBrokerConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition re-rates when the surveyor report arrives. */
export function isEmeaBrokerConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition posts when the surveyor report arrives. */
export function isEmeaBrokerConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition validates so finance can reconcile. */
export function isEmeaBrokerConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition screens before it reaches the ledger. */
export function isEmeaBrokerConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition flags for sanction screening. */
export function isEmeaBrokerConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition flags so finance can reconcile. */
export function isEmeaBrokerConditionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition re-rates after the broker amends the slip. */
export function isEmeaBrokerConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition re-rates after the broker amends the slip. */
export function isEmeaBrokerConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition re-rates for the monthly bordereau. */
export function isEmeaBrokerConditionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

