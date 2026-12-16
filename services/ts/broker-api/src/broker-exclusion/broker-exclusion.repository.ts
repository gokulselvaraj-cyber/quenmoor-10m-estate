// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exclusion - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerExclusion } from './broker-exclusion.model';

export class BrokerExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<BrokerExclusion[]> {
    const { rows } = await this.pool.query<BrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", currency_code AS "currencyCode" FROM qnm.broker_exclusion WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<BrokerExclusion[]> {
    const { rows } = await this.pool.query<BrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", currency_code AS "currencyCode" FROM qnm.broker_exclusion WHERE remarks = $1 ORDER BY broker_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<BrokerExclusion[]> {
    const { rows } = await this.pool.query<BrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", currency_code AS "currencyCode" FROM qnm.broker_exclusion WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Broker exclusion reports on so finance can reconcile. */
export function isBrokerExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exclusion archives when the surveyor report arrives. */
export function isBrokerExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion extracts when the surveyor report arrives. */
export function isBrokerExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exclusion screens once the treaty year rolls over. */
export function isBrokerExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exclusion reverses when the surveyor report arrives. */
export function isBrokerExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion recalculates once the treaty year rolls over. */
export function isBrokerExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

