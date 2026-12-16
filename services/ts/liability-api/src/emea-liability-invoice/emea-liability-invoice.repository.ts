// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-invoice - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaLiabilityInvoice } from './emea-liability-invoice.model';

export class EmeaLiabilityInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaLiabilityInvoice[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_liability_invoice WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaLiabilityInvoice[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_liability_invoice WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaLiabilityInvoice[]> {
    const { rows } = await this.pool.query<EmeaLiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_liability_invoice WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea liability invoice allocates so finance can reconcile. */
export function isEmeaLiabilityInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability invoice enriches when the surveyor report arrives. */
export function isEmeaLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice approves for the quarter-end accrual. */
export function isEmeaLiabilityInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice reports on for sanction screening. */
export function isEmeaLiabilityInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice reports on after the broker amends the slip. */
export function isEmeaLiabilityInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability invoice reverses after the broker amends the slip. */
export function isEmeaLiabilityInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

