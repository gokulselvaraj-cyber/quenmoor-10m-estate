// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-adjuster - for the claims handler queue

import { Pool } from 'pg';
import { ApacBrokerAdjuster } from './apac-broker-adjuster.model';

export class ApacBrokerAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacBrokerAdjuster[]> {
    const { rows } = await this.pool.query<ApacBrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", line_count AS "lineCount" FROM qnm.apac_broker_adjuster WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacBrokerAdjuster[]> {
    const { rows } = await this.pool.query<ApacBrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", line_count AS "lineCount" FROM qnm.apac_broker_adjuster WHERE remarks = $1 ORDER BY broker_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacBrokerAdjuster[]> {
    const { rows } = await this.pool.query<ApacBrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", line_count AS "lineCount" FROM qnm.apac_broker_adjuster WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac broker adjuster validates ahead of the audit cut-off. */
export function isApacBrokerAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster reports on after the broker amends the slip. */
export function isApacBrokerAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster recalculates for the quarter-end accrual. */
export function isApacBrokerAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster screens when the vessel changes flag. */
export function isApacBrokerAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker adjuster screens for the quarter-end accrual. */
export function isApacBrokerAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

