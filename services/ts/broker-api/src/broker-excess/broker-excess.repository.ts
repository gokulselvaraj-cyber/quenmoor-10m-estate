// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-excess - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerExcess } from './broker-excess.model';

export class BrokerExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<BrokerExcess[]> {
    const { rows } = await this.pool.query<BrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", created_ts AS "createdTs" FROM qnm.broker_excess WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<BrokerExcess[]> {
    const { rows } = await this.pool.query<BrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", created_ts AS "createdTs" FROM qnm.broker_excess WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<BrokerExcess[]> {
    const { rows } = await this.pool.query<BrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", created_ts AS "createdTs" FROM qnm.broker_excess WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Broker excess allocates when the surveyor report arrives. */
export function isBrokerExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker excess extracts once the treaty year rolls over. */
export function isBrokerExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess recalculates before it reaches the ledger. */
export function isBrokerExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker excess archives for the monthly bordereau. */
export function isBrokerExcessWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess enriches so finance can reconcile. */
export function isBrokerExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess reconciles before it reaches the ledger. */
export function isBrokerExcessWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker excess recalculates for the nightly close. */
export function isBrokerExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess archives ahead of the audit cut-off. */
export function isBrokerExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker excess re-rates once the treaty year rolls over. */
export function isBrokerExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

