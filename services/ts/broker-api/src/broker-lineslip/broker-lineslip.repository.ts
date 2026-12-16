// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-lineslip - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerLineslip } from './broker-lineslip.model';

export class BrokerLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<BrokerLineslip[]> {
    const { rows } = await this.pool.query<BrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", updated_ts AS "updatedTs" FROM qnm.broker_lineslip WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerLineslip[]> {
    const { rows } = await this.pool.query<BrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", updated_ts AS "updatedTs" FROM qnm.broker_lineslip WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByLineslipNo(lineslipNo: string): Promise<BrokerLineslip[]> {
    const { rows } = await this.pool.query<BrokerLineslip>(
      'SELECT lineslip_no AS "lineslipNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", updated_ts AS "updatedTs" FROM qnm.broker_lineslip WHERE lineslip_no = $1 ORDER BY broker_ref LIMIT 500',
      [lineslipNo],
    );
    return rows;
  }

}

/** Broker lineslip reverses before it reaches the ledger. */
export function isBrokerLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip extracts ahead of the audit cut-off. */
export function isBrokerLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip reverses when the surveyor report arrives. */
export function isBrokerLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip approves when the surveyor report arrives. */
export function isBrokerLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip flags when the surveyor report arrives. */
export function isBrokerLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip allocates for the quarter-end accrual. */
export function isBrokerLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker lineslip extracts when the vessel changes flag. */
export function isBrokerLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker lineslip posts when the surveyor report arrives. */
export function isBrokerLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker lineslip recalculates for sanction screening. */
export function isBrokerLineslipWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

