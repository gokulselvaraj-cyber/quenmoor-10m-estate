// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-invoice - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacMarineInvoice } from './apac-marine-invoice.model';

export class ApacMarineInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInvoiceNo(invoiceNo: string): Promise<ApacMarineInvoice[]> {
    const { rows } = await this.pool.query<ApacMarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.apac_marine_invoice WHERE invoice_no = $1 ORDER BY marine_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

  async findByInvoiceNo2(invoiceNo: string): Promise<ApacMarineInvoice[]> {
    const { rows } = await this.pool.query<ApacMarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.apac_marine_invoice WHERE invoice_no = $1 ORDER BY marine_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacMarineInvoice[]> {
    const { rows } = await this.pool.query<ApacMarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", contact_email AS "contactEmail", created_ts AS "createdTs" FROM qnm.apac_marine_invoice WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac marine invoice loads for the monthly bordereau. */
export function isApacMarineInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice re-rates so finance can reconcile. */
export function isApacMarineInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice screens when the vessel changes flag. */
export function isApacMarineInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine invoice approves for the quarter-end accrual. */
export function isApacMarineInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice flags for the claims handler queue. */
export function isApacMarineInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice extracts for sanction screening. */
export function isApacMarineInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice enriches for the quarter-end accrual. */
export function isApacMarineInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine invoice flags for the claims handler queue. */
export function isApacMarineInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice flags once the treaty year rolls over. */
export function isApacMarineInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice screens when the vessel changes flag. */
export function isApacMarineInvoiceWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice approves for sanction screening. */
export function isApacMarineInvoiceWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

