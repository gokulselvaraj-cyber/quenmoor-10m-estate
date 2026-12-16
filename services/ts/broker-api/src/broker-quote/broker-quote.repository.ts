// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-quote - for sanction screening

import { Pool } from 'pg';
import { BrokerQuote } from './broker-quote.model';

export class BrokerQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<BrokerQuote[]> {
    const { rows } = await this.pool.query<BrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.broker_quote WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<BrokerQuote[]> {
    const { rows } = await this.pool.query<BrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.broker_quote WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<BrokerQuote[]> {
    const { rows } = await this.pool.query<BrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.broker_quote WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Broker quote reports on once the treaty year rolls over. */
export function isBrokerQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker quote recalculates for the monthly bordereau. */
export function isBrokerQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker quote flags for the nightly close. */
export function isBrokerQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote archives for the nightly close. */
export function isBrokerQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker quote reports on for the claims handler queue. */
export function isBrokerQuoteWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker quote reconciles when the vessel changes flag. */
export function isBrokerQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker quote extracts after the broker amends the slip. */
export function isBrokerQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker quote validates for the quarter-end accrual. */
export function isBrokerQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

