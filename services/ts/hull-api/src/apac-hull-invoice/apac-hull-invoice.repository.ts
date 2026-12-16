// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-invoice - before it reaches the ledger

import { Pool } from 'pg';
import { ApacHullInvoice } from './apac-hull-invoice.model';

export class ApacHullInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacHullInvoice[]> {
    const { rows } = await this.pool.query<ApacHullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.apac_hull_invoice WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullInvoice[]> {
    const { rows } = await this.pool.query<ApacHullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.apac_hull_invoice WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacHullInvoice[]> {
    const { rows } = await this.pool.query<ApacHullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.apac_hull_invoice WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac hull invoice recalculates when the surveyor report arrives. */
export function isApacHullInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull invoice loads once the treaty year rolls over. */
export function isApacHullInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice reverses for the nightly close. */
export function isApacHullInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull invoice reverses for the quarter-end accrual. */
export function isApacHullInvoiceWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull invoice re-rates for the nightly close. */
export function isApacHullInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull invoice enriches when the surveyor report arrives. */
export function isApacHullInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

