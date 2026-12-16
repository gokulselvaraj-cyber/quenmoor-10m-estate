// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-insured - for the quarter-end accrual

import { Pool } from 'pg';
import { BrokerInsured } from './broker-insured.model';

export class BrokerInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<BrokerInsured[]> {
    const { rows } = await this.pool.query<BrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", voyage_ref AS "voyageRef" FROM qnm.broker_insured WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<BrokerInsured[]> {
    const { rows } = await this.pool.query<BrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", voyage_ref AS "voyageRef" FROM qnm.broker_insured WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<BrokerInsured[]> {
    const { rows } = await this.pool.query<BrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", approved_flag AS "approvedFlag", voyage_ref AS "voyageRef" FROM qnm.broker_insured WHERE remarks = $1 ORDER BY broker_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Broker insured reverses after the broker amends the slip. */
export function isBrokerInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured posts after the broker amends the slip. */
export function isBrokerInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker insured posts for the claims handler queue. */
export function isBrokerInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker insured reconciles once the treaty year rolls over. */
export function isBrokerInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker insured flags so finance can reconcile. */
export function isBrokerInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker insured allocates when the surveyor report arrives. */
export function isBrokerInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker insured flags after the broker amends the slip. */
export function isBrokerInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker insured reverses so finance can reconcile. */
export function isBrokerInsuredWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

