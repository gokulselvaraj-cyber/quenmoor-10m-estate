// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-excess - for the claims handler queue

import { Pool } from 'pg';
import { ApacBrokerExcess } from './apac-broker-excess.model';

export class ApacBrokerExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacBrokerExcess[]> {
    const { rows } = await this.pool.query<ApacBrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.apac_broker_excess WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacBrokerExcess[]> {
    const { rows } = await this.pool.query<ApacBrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.apac_broker_excess WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<ApacBrokerExcess[]> {
    const { rows } = await this.pool.query<ApacBrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.apac_broker_excess WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac broker excess posts when the vessel changes flag. */
export function isApacBrokerExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess archives for the quarter-end accrual. */
export function isApacBrokerExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker excess recalculates for the monthly bordereau. */
export function isApacBrokerExcessWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess reconciles for the monthly bordereau. */
export function isApacBrokerExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker excess posts for the claims handler queue. */
export function isApacBrokerExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker excess screens for the monthly bordereau. */
export function isApacBrokerExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker excess loads after the broker amends the slip. */
export function isApacBrokerExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess allocates when the vessel changes flag. */
export function isApacBrokerExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess reports on after the broker amends the slip. */
export function isApacBrokerExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

