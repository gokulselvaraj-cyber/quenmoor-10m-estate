// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-clause - for the nightly close

import { Pool } from 'pg';
import { BrokerClause } from './broker-clause.model';

export class BrokerClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<BrokerClause[]> {
    const { rows } = await this.pool.query<BrokerClause>(
      'SELECT clause_no AS "clauseNo", broker_ref AS "brokerRef", priority AS "priority", insured_name AS "insuredName" FROM qnm.broker_clause WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<BrokerClause[]> {
    const { rows } = await this.pool.query<BrokerClause>(
      'SELECT clause_no AS "clauseNo", broker_ref AS "brokerRef", priority AS "priority", insured_name AS "insuredName" FROM qnm.broker_clause WHERE priority = $1 ORDER BY broker_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerClause[]> {
    const { rows } = await this.pool.query<BrokerClause>(
      'SELECT clause_no AS "clauseNo", broker_ref AS "brokerRef", priority AS "priority", insured_name AS "insuredName" FROM qnm.broker_clause WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Broker clause approves after the broker amends the slip. */
export function isBrokerClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker clause recalculates for the nightly close. */
export function isBrokerClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker clause loads for the claims handler queue. */
export function isBrokerClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker clause re-rates for the claims handler queue. */
export function isBrokerClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker clause loads once the treaty year rolls over. */
export function isBrokerClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker clause reverses when the surveyor report arrives. */
export function isBrokerClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker clause reverses for the quarter-end accrual. */
export function isBrokerClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker clause screens for the claims handler queue. */
export function isBrokerClauseWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

