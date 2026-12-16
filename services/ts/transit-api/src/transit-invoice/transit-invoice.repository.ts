// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-invoice - when the vessel changes flag

import { Pool } from 'pg';
import { TransitInvoice } from './transit-invoice.model';

export class TransitInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<TransitInvoice[]> {
    const { rows } = await this.pool.query<TransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.transit_invoice WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitInvoice[]> {
    const { rows } = await this.pool.query<TransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.transit_invoice WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<TransitInvoice[]> {
    const { rows } = await this.pool.query<TransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", quantity AS "quantity", created_ts AS "createdTs" FROM qnm.transit_invoice WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Transit invoice reports on after the broker amends the slip. */
export function isTransitInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit invoice archives ahead of the audit cut-off. */
export function isTransitInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice reconciles after the broker amends the slip. */
export function isTransitInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice posts when the surveyor report arrives. */
export function isTransitInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice posts when the vessel changes flag. */
export function isTransitInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit invoice reconciles for the quarter-end accrual. */
export function isTransitInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit invoice extracts once the treaty year rolls over. */
export function isTransitInvoiceWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit invoice extracts before it reaches the ledger. */
export function isTransitInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

