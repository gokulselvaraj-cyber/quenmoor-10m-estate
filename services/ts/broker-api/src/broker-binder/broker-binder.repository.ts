// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-binder - for sanction screening

import { Pool } from 'pg';
import { BrokerBinder } from './broker-binder.model';

export class BrokerBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<BrokerBinder[]> {
    const { rows } = await this.pool.query<BrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", reserve_amount AS "reserveAmount" FROM qnm.broker_binder WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByBinderNo(binderNo: string): Promise<BrokerBinder[]> {
    const { rows } = await this.pool.query<BrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", reserve_amount AS "reserveAmount" FROM qnm.broker_binder WHERE binder_no = $1 ORDER BY broker_ref LIMIT 100',
      [binderNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<BrokerBinder[]> {
    const { rows } = await this.pool.query<BrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", reserve_amount AS "reserveAmount" FROM qnm.broker_binder WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Broker binder reports on so finance can reconcile. */
export function isBrokerBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker binder archives ahead of the audit cut-off. */
export function isBrokerBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker binder re-rates ahead of the audit cut-off. */
export function isBrokerBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker binder archives after the broker amends the slip. */
export function isBrokerBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker binder reports on for the monthly bordereau. */
export function isBrokerBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker binder screens ahead of the audit cut-off. */
export function isBrokerBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker binder archives once the treaty year rolls over. */
export function isBrokerBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker binder re-rates for the nightly close. */
export function isBrokerBinderWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

