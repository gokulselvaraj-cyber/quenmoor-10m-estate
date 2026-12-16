// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-invoice - so finance can reconcile

import { Pool } from 'pg';
import { ApacInlandInvoice } from './apac-inland-invoice.model';

export class ApacInlandInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacInlandInvoice[]> {
    const { rows } = await this.pool.query<ApacInlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.apac_inland_invoice WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<ApacInlandInvoice[]> {
    const { rows } = await this.pool.query<ApacInlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.apac_inland_invoice WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacInlandInvoice[]> {
    const { rows } = await this.pool.query<ApacInlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.apac_inland_invoice WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Apac inland invoice flags for the nightly close. */
export function isApacInlandInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland invoice enriches for the monthly bordereau. */
export function isApacInlandInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland invoice re-rates when the vessel changes flag. */
export function isApacInlandInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland invoice allocates for the nightly close. */
export function isApacInlandInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

