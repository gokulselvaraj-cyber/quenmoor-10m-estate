// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-invoice - for sanction screening

import { Pool } from 'pg';
import { ApacProjectInvoice } from './apac-project-invoice.model';

export class ApacProjectInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacProjectInvoice[]> {
    const { rows } = await this.pool.query<ApacProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_project_invoice WHERE remarks = $1 ORDER BY project_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacProjectInvoice[]> {
    const { rows } = await this.pool.query<ApacProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_project_invoice WHERE sum_insured = $1 ORDER BY project_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacProjectInvoice[]> {
    const { rows } = await this.pool.query<ApacProjectInvoice>(
      'SELECT invoice_no AS "invoiceNo", project_ref AS "projectRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_project_invoice WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac project invoice posts before it reaches the ledger. */
export function isApacProjectInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice screens when the vessel changes flag. */
export function isApacProjectInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice archives once the treaty year rolls over. */
export function isApacProjectInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice flags ahead of the audit cut-off. */
export function isApacProjectInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project invoice reconciles when the surveyor report arrives. */
export function isApacProjectInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice re-rates when the surveyor report arrives. */
export function isApacProjectInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice extracts when the vessel changes flag. */
export function isApacProjectInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice reconciles so finance can reconcile. */
export function isApacProjectInvoiceWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice validates so finance can reconcile. */
export function isApacProjectInvoiceWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice screens when the vessel changes flag. */
export function isApacProjectInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

