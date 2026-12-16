// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-invoice - for the claims handler queue

import { Pool } from 'pg';
import { ReinsuranceInvoice } from './reinsurance-invoice.model';

export class ReinsuranceInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInvoiceNo(invoiceNo: string): Promise<ReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<ReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.reinsurance_invoice WHERE invoice_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [invoiceNo],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<ReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.reinsurance_invoice WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<ReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.reinsurance_invoice WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Reinsurance invoice screens ahead of the audit cut-off. */
export function isReinsuranceInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice reports on ahead of the audit cut-off. */
export function isReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice reverses so finance can reconcile. */
export function isReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice extracts for the nightly close. */
export function isReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

