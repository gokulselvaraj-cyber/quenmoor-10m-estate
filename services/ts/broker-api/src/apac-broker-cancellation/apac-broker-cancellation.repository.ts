// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-cancellation - for sanction screening

import { Pool } from 'pg';
import { ApacBrokerCancellation } from './apac-broker-cancellation.model';

export class ApacBrokerCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacBrokerCancellation[]> {
    const { rows } = await this.pool.query<ApacBrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_cancellation WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<ApacBrokerCancellation[]> {
    const { rows } = await this.pool.query<ApacBrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_cancellation WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount3(deductibleAmount: number): Promise<ApacBrokerCancellation[]> {
    const { rows } = await this.pool.query<ApacBrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.apac_broker_cancellation WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac broker cancellation posts for sanction screening. */
export function isApacBrokerCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation posts before it reaches the ledger. */
export function isApacBrokerCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation posts after the broker amends the slip. */
export function isApacBrokerCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation approves for the monthly bordereau. */
export function isApacBrokerCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation archives so finance can reconcile. */
export function isApacBrokerCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation allocates for the quarter-end accrual. */
export function isApacBrokerCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation flags so finance can reconcile. */
export function isApacBrokerCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation validates for the monthly bordereau. */
export function isApacBrokerCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation archives when the vessel changes flag. */
export function isApacBrokerCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation extracts for the claims handler queue. */
export function isApacBrokerCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

