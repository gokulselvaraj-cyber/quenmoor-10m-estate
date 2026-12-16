// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-invoice - when the vessel changes flag

import { Pool } from 'pg';
import { ApacLiabilityInvoice } from './apac-liability-invoice.model';

export class ApacLiabilityInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacLiabilityInvoice[]> {
    const { rows } = await this.pool.query<ApacLiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", created_by AS "createdBy", treaty_ref AS "treatyRef" FROM qnm.apac_liability_invoice WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacLiabilityInvoice[]> {
    const { rows } = await this.pool.query<ApacLiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", created_by AS "createdBy", treaty_ref AS "treatyRef" FROM qnm.apac_liability_invoice WHERE currency_code = $1 ORDER BY liability_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByInvoiceNo(invoiceNo: string): Promise<ApacLiabilityInvoice[]> {
    const { rows } = await this.pool.query<ApacLiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", created_by AS "createdBy", treaty_ref AS "treatyRef" FROM qnm.apac_liability_invoice WHERE invoice_no = $1 ORDER BY liability_ref LIMIT 100',
      [invoiceNo],
    );
    return rows;
  }

}

/** Apac liability invoice approves for sanction screening. */
export function isApacLiabilityInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice posts once the treaty year rolls over. */
export function isApacLiabilityInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice validates before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice flags ahead of the audit cut-off. */
export function isApacLiabilityInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice posts after the broker amends the slip. */
export function isApacLiabilityInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice allocates when the surveyor report arrives. */
export function isApacLiabilityInvoiceWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice enriches before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice flags so finance can reconcile. */
export function isApacLiabilityInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

