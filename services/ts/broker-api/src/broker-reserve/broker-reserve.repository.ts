// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-reserve - for the claims handler queue

import { Pool } from 'pg';
import { BrokerReserve } from './broker-reserve.model';

export class BrokerReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<BrokerReserve[]> {
    const { rows } = await this.pool.query<BrokerReserve>(
      'SELECT reserve_no AS "reserveNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.broker_reserve WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<BrokerReserve[]> {
    const { rows } = await this.pool.query<BrokerReserve>(
      'SELECT reserve_no AS "reserveNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.broker_reserve WHERE quantity = $1 ORDER BY broker_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<BrokerReserve[]> {
    const { rows } = await this.pool.query<BrokerReserve>(
      'SELECT reserve_no AS "reserveNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", voyage_ref AS "voyageRef" FROM qnm.broker_reserve WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Broker reserve enriches for the quarter-end accrual. */
export function isBrokerReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve loads for the monthly bordereau. */
export function isBrokerReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve reconciles for the claims handler queue. */
export function isBrokerReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reserve validates for sanction screening. */
export function isBrokerReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve posts before it reaches the ledger. */
export function isBrokerReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve enriches before it reaches the ledger. */
export function isBrokerReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

