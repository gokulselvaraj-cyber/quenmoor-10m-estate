// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-settlement - for the monthly bordereau

import { Pool } from 'pg';
import { BrokerSettlement } from './broker-settlement.model';

export class BrokerSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<BrokerSettlement[]> {
    const { rows } = await this.pool.query<BrokerSettlement>(
      'SELECT settlement_no AS "settlementNo", broker_ref AS "brokerRef", peril_code AS "perilCode", quantity AS "quantity" FROM qnm.broker_settlement WHERE quantity = $1 ORDER BY broker_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findBySettlementNo(settlementNo: string): Promise<BrokerSettlement[]> {
    const { rows } = await this.pool.query<BrokerSettlement>(
      'SELECT settlement_no AS "settlementNo", broker_ref AS "brokerRef", peril_code AS "perilCode", quantity AS "quantity" FROM qnm.broker_settlement WHERE settlement_no = $1 ORDER BY broker_ref LIMIT 100',
      [settlementNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<BrokerSettlement[]> {
    const { rows } = await this.pool.query<BrokerSettlement>(
      'SELECT settlement_no AS "settlementNo", broker_ref AS "brokerRef", peril_code AS "perilCode", quantity AS "quantity" FROM qnm.broker_settlement WHERE effective_date = $1 ORDER BY broker_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Broker settlement screens ahead of the audit cut-off. */
export function isBrokerSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker settlement allocates so finance can reconcile. */
export function isBrokerSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker settlement validates for the nightly close. */
export function isBrokerSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker settlement archives after the broker amends the slip. */
export function isBrokerSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker settlement screens before it reaches the ledger. */
export function isBrokerSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker settlement archives for sanction screening. */
export function isBrokerSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker settlement reports on for the nightly close. */
export function isBrokerSettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

