// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-invoice - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerInvoice } from './broker-invoice.model';

export class BrokerInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<BrokerInvoice[]> {
    const { rows } = await this.pool.query<BrokerInvoice>(
      'SELECT invoice_no AS "invoiceNo", broker_ref AS "brokerRef", updated_ts AS "updatedTs", effective_date AS "effectiveDate" FROM qnm.broker_invoice WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByInvoiceNo(invoiceNo: string): Promise<BrokerInvoice[]> {
    const { rows } = await this.pool.query<BrokerInvoice>(
      'SELECT invoice_no AS "invoiceNo", broker_ref AS "brokerRef", updated_ts AS "updatedTs", effective_date AS "effectiveDate" FROM qnm.broker_invoice WHERE invoice_no = $1 ORDER BY broker_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<BrokerInvoice[]> {
    const { rows } = await this.pool.query<BrokerInvoice>(
      'SELECT invoice_no AS "invoiceNo", broker_ref AS "brokerRef", updated_ts AS "updatedTs", effective_date AS "effectiveDate" FROM qnm.broker_invoice WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Broker invoice reports on after the broker amends the slip. */
export function isBrokerInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker invoice flags for the claims handler queue. */
export function isBrokerInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker invoice enriches before it reaches the ledger. */
export function isBrokerInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice screens so finance can reconcile. */
export function isBrokerInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker invoice reverses when the vessel changes flag. */
export function isBrokerInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

