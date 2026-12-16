// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-currency - for the quarter-end accrual

import { Pool } from 'pg';
import { BrokerCurrency } from './broker-currency.model';

export class BrokerCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<BrokerCurrency[]> {
    const { rows } = await this.pool.query<BrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", net_amount AS "netAmount" FROM qnm.broker_currency WHERE net_amount = $1 ORDER BY broker_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerCurrency[]> {
    const { rows } = await this.pool.query<BrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", net_amount AS "netAmount" FROM qnm.broker_currency WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<BrokerCurrency[]> {
    const { rows } = await this.pool.query<BrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", net_amount AS "netAmount" FROM qnm.broker_currency WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Broker currency flags for the monthly bordereau. */
export function isBrokerCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency extracts so finance can reconcile. */
export function isBrokerCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency screens for the quarter-end accrual. */
export function isBrokerCurrencyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency screens before it reaches the ledger. */
export function isBrokerCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker currency screens after the broker amends the slip. */
export function isBrokerCurrencyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker currency reconciles for the quarter-end accrual. */
export function isBrokerCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency validates for the quarter-end accrual. */
export function isBrokerCurrencyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker currency reconciles for the nightly close. */
export function isBrokerCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker currency extracts when the surveyor report arrives. */
export function isBrokerCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

