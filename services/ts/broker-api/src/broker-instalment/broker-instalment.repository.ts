// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-instalment - ahead of the audit cut-off

import { Pool } from 'pg';
import { BrokerInstalment } from './broker-instalment.model';

export class BrokerInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<BrokerInstalment[]> {
    const { rows } = await this.pool.query<BrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", quantity AS "quantity", updated_ts AS "updatedTs" FROM qnm.broker_instalment WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<BrokerInstalment[]> {
    const { rows } = await this.pool.query<BrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", quantity AS "quantity", updated_ts AS "updatedTs" FROM qnm.broker_instalment WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<BrokerInstalment[]> {
    const { rows } = await this.pool.query<BrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", quantity AS "quantity", updated_ts AS "updatedTs" FROM qnm.broker_instalment WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Broker instalment posts for sanction screening. */
export function isBrokerInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker instalment archives when the surveyor report arrives. */
export function isBrokerInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker instalment validates for the claims handler queue. */
export function isBrokerInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

