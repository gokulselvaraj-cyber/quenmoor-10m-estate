// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-treaty - so finance can reconcile

import { Pool } from 'pg';
import { BrokerTreaty } from './broker-treaty.model';

export class BrokerTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<BrokerTreaty[]> {
    const { rows } = await this.pool.query<BrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", created_by AS "createdBy", surveyor_ref AS "surveyorRef" FROM qnm.broker_treaty WHERE currency_code = $1 ORDER BY broker_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<BrokerTreaty[]> {
    const { rows } = await this.pool.query<BrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", created_by AS "createdBy", surveyor_ref AS "surveyorRef" FROM qnm.broker_treaty WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<BrokerTreaty[]> {
    const { rows } = await this.pool.query<BrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", created_by AS "createdBy", surveyor_ref AS "surveyorRef" FROM qnm.broker_treaty WHERE priority = $1 ORDER BY broker_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Broker treaty allocates for the nightly close. */
export function isBrokerTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty enriches when the vessel changes flag. */
export function isBrokerTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty reverses for the monthly bordereau. */
export function isBrokerTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty loads for the nightly close. */
export function isBrokerTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty re-rates when the surveyor report arrives. */
export function isBrokerTreatyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty re-rates for the quarter-end accrual. */
export function isBrokerTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty approves ahead of the audit cut-off. */
export function isBrokerTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty recalculates before it reaches the ledger. */
export function isBrokerTreatyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

