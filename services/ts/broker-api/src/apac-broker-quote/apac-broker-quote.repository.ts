// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-quote - after the broker amends the slip

import { Pool } from 'pg';
import { ApacBrokerQuote } from './apac-broker-quote.model';

export class ApacBrokerQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacBrokerQuote[]> {
    const { rows } = await this.pool.query<ApacBrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.apac_broker_quote WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacBrokerQuote[]> {
    const { rows } = await this.pool.query<ApacBrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.apac_broker_quote WHERE effective_date = $1 ORDER BY broker_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacBrokerQuote[]> {
    const { rows } = await this.pool.query<ApacBrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.apac_broker_quote WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac broker quote reports on for the nightly close. */
export function isApacBrokerQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote approves once the treaty year rolls over. */
export function isApacBrokerQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote loads before it reaches the ledger. */
export function isApacBrokerQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker quote loads when the vessel changes flag. */
export function isApacBrokerQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker quote reports on when the surveyor report arrives. */
export function isApacBrokerQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker quote reports on for the claims handler queue. */
export function isApacBrokerQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

