// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-invoice - after the broker amends the slip

import { Pool } from 'pg';
import { MarineInvoice } from './marine-invoice.model';

export class MarineInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInvoiceNo(invoiceNo: string): Promise<MarineInvoice[]> {
    const { rows } = await this.pool.query<MarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.marine_invoice WHERE invoice_no = $1 ORDER BY marine_ref LIMIT 100',
      [invoiceNo],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<MarineInvoice[]> {
    const { rows } = await this.pool.query<MarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.marine_invoice WHERE peril_code = $1 ORDER BY marine_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<MarineInvoice[]> {
    const { rows } = await this.pool.query<MarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", created_by AS "createdBy", container_count AS "containerCount" FROM qnm.marine_invoice WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Marine invoice screens for the quarter-end accrual. */
export function isMarineInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice reports on before it reaches the ledger. */
export function isMarineInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice validates for the nightly close. */
export function isMarineInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice recalculates ahead of the audit cut-off. */
export function isMarineInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice recalculates before it reaches the ledger. */
export function isMarineInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice enriches for sanction screening. */
export function isMarineInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice flags once the treaty year rolls over. */
export function isMarineInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice reverses once the treaty year rolls over. */
export function isMarineInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice archives so finance can reconcile. */
export function isMarineInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine invoice reconciles for sanction screening. */
export function isMarineInvoiceWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

