// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reserve - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaBrokerReserve } from './emea-broker-reserve.model';

export class EmeaBrokerReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaBrokerReserve[]> {
    const { rows } = await this.pool.query<EmeaBrokerReserve>(
      'SELECT reserve_no AS "reserveNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", container_count AS "containerCount" FROM qnm.emea_broker_reserve WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaBrokerReserve[]> {
    const { rows } = await this.pool.query<EmeaBrokerReserve>(
      'SELECT reserve_no AS "reserveNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", container_count AS "containerCount" FROM qnm.emea_broker_reserve WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaBrokerReserve[]> {
    const { rows } = await this.pool.query<EmeaBrokerReserve>(
      'SELECT reserve_no AS "reserveNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", container_count AS "containerCount" FROM qnm.emea_broker_reserve WHERE priority = $1 ORDER BY broker_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea broker reserve loads for the quarter-end accrual. */
export function isEmeaBrokerReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reserve screens for the nightly close. */
export function isEmeaBrokerReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve recalculates when the vessel changes flag. */
export function isEmeaBrokerReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve screens for the claims handler queue. */
export function isEmeaBrokerReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker reserve enriches after the broker amends the slip. */
export function isEmeaBrokerReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reconciles when the surveyor report arrives. */
export function isEmeaBrokerReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve loads when the surveyor report arrives. */
export function isEmeaBrokerReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reserve flags after the broker amends the slip. */
export function isEmeaBrokerReserveWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reconciles when the surveyor report arrives. */
export function isEmeaBrokerReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve recalculates after the broker amends the slip. */
export function isEmeaBrokerReserveWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reserve reports on ahead of the audit cut-off. */
export function isEmeaBrokerReserveWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

