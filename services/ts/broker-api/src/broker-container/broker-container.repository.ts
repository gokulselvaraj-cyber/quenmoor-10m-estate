// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-container - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerContainer } from './broker-container.model';

export class BrokerContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<BrokerContainer[]> {
    const { rows } = await this.pool.query<BrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", rate_pct AS "ratePct" FROM qnm.broker_container WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<BrokerContainer[]> {
    const { rows } = await this.pool.query<BrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", rate_pct AS "ratePct" FROM qnm.broker_container WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<BrokerContainer[]> {
    const { rows } = await this.pool.query<BrokerContainer>(
      'SELECT container_no AS "containerNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", rate_pct AS "ratePct" FROM qnm.broker_container WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Broker container archives when the vessel changes flag. */
export function isBrokerContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker container allocates before it reaches the ledger. */
export function isBrokerContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container re-rates once the treaty year rolls over. */
export function isBrokerContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container approves when the surveyor report arrives. */
export function isBrokerContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container validates so finance can reconcile. */
export function isBrokerContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container allocates for the quarter-end accrual. */
export function isBrokerContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

