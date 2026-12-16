// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-limit - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaBrokerLimit } from './emea-broker-limit.model';

export class EmeaBrokerLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaBrokerLimit[]> {
    const { rows } = await this.pool.query<EmeaBrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", container_count AS "containerCount" FROM qnm.emea_broker_limit WHERE net_amount = $1 ORDER BY broker_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaBrokerLimit[]> {
    const { rows } = await this.pool.query<EmeaBrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", container_count AS "containerCount" FROM qnm.emea_broker_limit WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByLimitNo(limitNo: string): Promise<EmeaBrokerLimit[]> {
    const { rows } = await this.pool.query<EmeaBrokerLimit>(
      'SELECT limit_no AS "limitNo", broker_ref AS "brokerRef", vessel_name AS "vesselName", container_count AS "containerCount" FROM qnm.emea_broker_limit WHERE limit_no = $1 ORDER BY broker_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

}

/** Emea broker limit archives when the vessel changes flag. */
export function isEmeaBrokerLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker limit extracts when the vessel changes flag. */
export function isEmeaBrokerLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit screens for the claims handler queue. */
export function isEmeaBrokerLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit loads ahead of the audit cut-off. */
export function isEmeaBrokerLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker limit flags for the monthly bordereau. */
export function isEmeaBrokerLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker limit extracts once the treaty year rolls over. */
export function isEmeaBrokerLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker limit extracts when the vessel changes flag. */
export function isEmeaBrokerLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit allocates when the vessel changes flag. */
export function isEmeaBrokerLimitWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker limit validates so finance can reconcile. */
export function isEmeaBrokerLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit allocates before it reaches the ledger. */
export function isEmeaBrokerLimitWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit flags after the broker amends the slip. */
export function isEmeaBrokerLimitWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

