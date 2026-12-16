// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-invoice - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStorageInvoice } from './emea-storage-invoice.model';

export class EmeaStorageInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaStorageInvoice[]> {
    const { rows } = await this.pool.query<EmeaStorageInvoice>(
      'SELECT invoice_no AS "invoiceNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_storage_invoice WHERE status_code = $1 ORDER BY storage_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaStorageInvoice[]> {
    const { rows } = await this.pool.query<EmeaStorageInvoice>(
      'SELECT invoice_no AS "invoiceNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_storage_invoice WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByInvoiceNo(invoiceNo: string): Promise<EmeaStorageInvoice[]> {
    const { rows } = await this.pool.query<EmeaStorageInvoice>(
      'SELECT invoice_no AS "invoiceNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_storage_invoice WHERE invoice_no = $1 ORDER BY storage_ref LIMIT 100',
      [invoiceNo],
    );
    return rows;
  }

}

/** Emea storage invoice reports on after the broker amends the slip. */
export function isEmeaStorageInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage invoice reports on when the surveyor report arrives. */
export function isEmeaStorageInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage invoice loads when the vessel changes flag. */
export function isEmeaStorageInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

