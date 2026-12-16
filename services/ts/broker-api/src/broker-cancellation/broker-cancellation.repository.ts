// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-cancellation - after the broker amends the slip

import { Pool } from 'pg';
import { BrokerCancellation } from './broker-cancellation.model';

export class BrokerCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<BrokerCancellation[]> {
    const { rows } = await this.pool.query<BrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", created_by AS "createdBy" FROM qnm.broker_cancellation WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<BrokerCancellation[]> {
    const { rows } = await this.pool.query<BrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", created_by AS "createdBy" FROM qnm.broker_cancellation WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<BrokerCancellation[]> {
    const { rows } = await this.pool.query<BrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", currency_code AS "currencyCode", created_by AS "createdBy" FROM qnm.broker_cancellation WHERE created_by = $1 ORDER BY broker_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Broker cancellation screens before it reaches the ledger. */
export function isBrokerCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cancellation recalculates for the claims handler queue. */
export function isBrokerCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cancellation reports on for the claims handler queue. */
export function isBrokerCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cancellation reconciles when the surveyor report arrives. */
export function isBrokerCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cancellation loads for the quarter-end accrual. */
export function isBrokerCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cancellation reconciles for the quarter-end accrual. */
export function isBrokerCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cancellation enriches ahead of the audit cut-off. */
export function isBrokerCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cancellation approves for the quarter-end accrual. */
export function isBrokerCancellationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

