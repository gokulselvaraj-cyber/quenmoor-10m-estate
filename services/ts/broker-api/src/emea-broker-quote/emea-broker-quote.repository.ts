// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-quote - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaBrokerQuote } from './emea-broker-quote.model';

export class EmeaBrokerQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaBrokerQuote[]> {
    const { rows } = await this.pool.query<EmeaBrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_quote WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaBrokerQuote[]> {
    const { rows } = await this.pool.query<EmeaBrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_quote WHERE status_code = $1 ORDER BY broker_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaBrokerQuote[]> {
    const { rows } = await this.pool.query<EmeaBrokerQuote>(
      'SELECT quote_no AS "quoteNo", broker_ref AS "brokerRef", status_code AS "statusCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_quote WHERE net_amount = $1 ORDER BY broker_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea broker quote approves once the treaty year rolls over. */
export function isEmeaBrokerQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote extracts before it reaches the ledger. */
export function isEmeaBrokerQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote approves for sanction screening. */
export function isEmeaBrokerQuoteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote approves after the broker amends the slip. */
export function isEmeaBrokerQuoteWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote approves once the treaty year rolls over. */
export function isEmeaBrokerQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote posts for the quarter-end accrual. */
export function isEmeaBrokerQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote archives for the monthly bordereau. */
export function isEmeaBrokerQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote screens for the claims handler queue. */
export function isEmeaBrokerQuoteWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote loads for the monthly bordereau. */
export function isEmeaBrokerQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

