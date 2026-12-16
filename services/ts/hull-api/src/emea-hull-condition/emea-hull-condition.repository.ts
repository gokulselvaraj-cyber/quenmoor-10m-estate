// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-condition - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaHullCondition } from './emea-hull-condition.model';

export class EmeaHullConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaHullCondition[]> {
    const { rows } = await this.pool.query<EmeaHullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.emea_hull_condition WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaHullCondition[]> {
    const { rows } = await this.pool.query<EmeaHullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.emea_hull_condition WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef3(brokerRef: string): Promise<EmeaHullCondition[]> {
    const { rows } = await this.pool.query<EmeaHullCondition>(
      'SELECT condition_no AS "conditionNo", hull_ref AS "hullRef", broker_ref AS "brokerRef", peril_code AS "perilCode" FROM qnm.emea_hull_condition WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea hull condition reconciles after the broker amends the slip. */
export function isEmeaHullConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull condition reconciles for the monthly bordereau. */
export function isEmeaHullConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull condition reconciles for the quarter-end accrual. */
export function isEmeaHullConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull condition screens for the claims handler queue. */
export function isEmeaHullConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

