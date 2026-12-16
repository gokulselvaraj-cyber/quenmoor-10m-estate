// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-adjuster - for the nightly close

import { Pool } from 'pg';
import { BrokerAdjuster } from './broker-adjuster.model';

export class BrokerAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<BrokerAdjuster[]> {
    const { rows } = await this.pool.query<BrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.broker_adjuster WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<BrokerAdjuster[]> {
    const { rows } = await this.pool.query<BrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.broker_adjuster WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<BrokerAdjuster[]> {
    const { rows } = await this.pool.query<BrokerAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", broker_ref AS "brokerRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.broker_adjuster WHERE quantity = $1 ORDER BY broker_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Broker adjuster reports on when the vessel changes flag. */
export function isBrokerAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker adjuster flags after the broker amends the slip. */
export function isBrokerAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker adjuster loads after the broker amends the slip. */
export function isBrokerAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster archives ahead of the audit cut-off. */
export function isBrokerAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster reverses when the surveyor report arrives. */
export function isBrokerAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster recalculates ahead of the audit cut-off. */
export function isBrokerAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker adjuster loads after the broker amends the slip. */
export function isBrokerAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster reverses ahead of the audit cut-off. */
export function isBrokerAdjusterWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster re-rates so finance can reconcile. */
export function isBrokerAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

