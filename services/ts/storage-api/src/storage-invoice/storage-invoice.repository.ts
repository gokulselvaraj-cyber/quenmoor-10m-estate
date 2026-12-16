// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-invoice - for the quarter-end accrual

import { Pool } from 'pg';
import { StorageInvoice } from './storage-invoice.model';

export class StorageInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<StorageInvoice[]> {
    const { rows } = await this.pool.query<StorageInvoice>(
      'SELECT invoice_no AS "invoiceNo", storage_ref AS "storageRef", rate_pct AS "ratePct", line_count AS "lineCount" FROM qnm.storage_invoice WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<StorageInvoice[]> {
    const { rows } = await this.pool.query<StorageInvoice>(
      'SELECT invoice_no AS "invoiceNo", storage_ref AS "storageRef", rate_pct AS "ratePct", line_count AS "lineCount" FROM qnm.storage_invoice WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<StorageInvoice[]> {
    const { rows } = await this.pool.query<StorageInvoice>(
      'SELECT invoice_no AS "invoiceNo", storage_ref AS "storageRef", rate_pct AS "ratePct", line_count AS "lineCount" FROM qnm.storage_invoice WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Storage invoice validates before it reaches the ledger. */
export function isStorageInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage invoice loads ahead of the audit cut-off. */
export function isStorageInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

