// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-currency - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacOffshoreCurrency } from './apac-offshore-currency.model';

export class ApacOffshoreCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacOffshoreCurrency[]> {
    const { rows } = await this.pool.query<ApacOffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", quantity AS "quantity" FROM qnm.apac_offshore_currency WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreCurrency[]> {
    const { rows } = await this.pool.query<ApacOffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", quantity AS "quantity" FROM qnm.apac_offshore_currency WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacOffshoreCurrency[]> {
    const { rows } = await this.pool.query<ApacOffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", quantity AS "quantity" FROM qnm.apac_offshore_currency WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac offshore currency reverses before it reaches the ledger. */
export function isApacOffshoreCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency approves so finance can reconcile. */
export function isApacOffshoreCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency recalculates so finance can reconcile. */
export function isApacOffshoreCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency enriches for the monthly bordereau. */
export function isApacOffshoreCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency archives before it reaches the ledger. */
export function isApacOffshoreCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency extracts once the treaty year rolls over. */
export function isApacOffshoreCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore currency validates when the vessel changes flag. */
export function isApacOffshoreCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency screens so finance can reconcile. */
export function isApacOffshoreCurrencyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore currency reports on once the treaty year rolls over. */
export function isApacOffshoreCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

