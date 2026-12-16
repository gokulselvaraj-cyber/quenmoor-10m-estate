// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-binder - for sanction screening

import { Pool } from 'pg';
import { ApacBrokerBinder } from './apac-broker-binder.model';

export class ApacBrokerBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacBrokerBinder[]> {
    const { rows } = await this.pool.query<ApacBrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", quantity AS "quantity" FROM qnm.apac_broker_binder WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<ApacBrokerBinder[]> {
    const { rows } = await this.pool.query<ApacBrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", quantity AS "quantity" FROM qnm.apac_broker_binder WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount3(containerCount: number): Promise<ApacBrokerBinder[]> {
    const { rows } = await this.pool.query<ApacBrokerBinder>(
      'SELECT binder_no AS "binderNo", broker_ref AS "brokerRef", tax_amount AS "taxAmount", quantity AS "quantity" FROM qnm.apac_broker_binder WHERE container_count = $1 ORDER BY broker_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Apac broker binder reverses so finance can reconcile. */
export function isApacBrokerBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder reconciles after the broker amends the slip. */
export function isApacBrokerBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder screens for the monthly bordereau. */
export function isApacBrokerBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder archives when the vessel changes flag. */
export function isApacBrokerBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder reconciles for the monthly bordereau. */
export function isApacBrokerBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

