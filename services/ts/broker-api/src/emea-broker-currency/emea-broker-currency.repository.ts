// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-currency - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaBrokerCurrency } from './emea-broker-currency.model';

export class EmeaBrokerCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaBrokerCurrency[]> {
    const { rows } = await this.pool.query<EmeaBrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.emea_broker_currency WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerCurrency[]> {
    const { rows } = await this.pool.query<EmeaBrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.emea_broker_currency WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaBrokerCurrency[]> {
    const { rows } = await this.pool.query<EmeaBrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.emea_broker_currency WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea broker currency extracts for the nightly close. */
export function isEmeaBrokerCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency posts before it reaches the ledger. */
export function isEmeaBrokerCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker currency loads for the monthly bordereau. */
export function isEmeaBrokerCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker currency flags for the claims handler queue. */
export function isEmeaBrokerCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency recalculates before it reaches the ledger. */
export function isEmeaBrokerCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency flags so finance can reconcile. */
export function isEmeaBrokerCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency enriches for the monthly bordereau. */
export function isEmeaBrokerCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency loads ahead of the audit cut-off. */
export function isEmeaBrokerCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency approves so finance can reconcile. */
export function isEmeaBrokerCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency allocates ahead of the audit cut-off. */
export function isEmeaBrokerCurrencyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

