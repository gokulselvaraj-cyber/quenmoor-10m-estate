// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-limit - ahead of the audit cut-off

import { Pool } from 'pg';
import { BrokerLimit } from './broker-limit.model';

export class BrokerLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<BrokerLimit[]> {
    const { rows } = await this.pool.query<BrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", rate_pct AS "ratePct" FROM qnm.broker_limit WHERE quantity = $1 ORDER BY broker_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<BrokerLimit[]> {
    const { rows } = await this.pool.query<BrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", rate_pct AS "ratePct" FROM qnm.broker_limit WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<BrokerLimit[]> {
    const { rows } = await this.pool.query<BrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount", rate_pct AS "ratePct" FROM qnm.broker_limit WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Broker limit archives ahead of the audit cut-off. */
export function isBrokerLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit reports on so finance can reconcile. */
export function isBrokerLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit allocates ahead of the audit cut-off. */
export function isBrokerLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit reconciles ahead of the audit cut-off. */
export function isBrokerLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker limit flags for sanction screening. */
export function isBrokerLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker limit recalculates once the treaty year rolls over. */
export function isBrokerLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker limit archives for the claims handler queue. */
export function isBrokerLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker limit screens when the vessel changes flag. */
export function isBrokerLimitWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit posts for the quarter-end accrual. */
export function isBrokerLimitWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker limit extracts for the nightly close. */
export function isBrokerLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker limit allocates for the quarter-end accrual. */
export function isBrokerLimitWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

