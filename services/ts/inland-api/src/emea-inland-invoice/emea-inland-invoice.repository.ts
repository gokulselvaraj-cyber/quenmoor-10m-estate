// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-invoice - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaInlandInvoice } from './emea-inland-invoice.model';

export class EmeaInlandInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaInlandInvoice[]> {
    const { rows } = await this.pool.query<EmeaInlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_invoice WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaInlandInvoice[]> {
    const { rows } = await this.pool.query<EmeaInlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_invoice WHERE created_by = $1 ORDER BY inland_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandInvoice[]> {
    const { rows } = await this.pool.query<EmeaInlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_invoice WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Emea inland invoice loads for the claims handler queue. */
export function isEmeaInlandInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice validates for sanction screening. */
export function isEmeaInlandInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland invoice posts for the monthly bordereau. */
export function isEmeaInlandInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland invoice recalculates for the claims handler queue. */
export function isEmeaInlandInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice loads when the vessel changes flag. */
export function isEmeaInlandInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice screens once the treaty year rolls over. */
export function isEmeaInlandInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland invoice reports on for the nightly close. */
export function isEmeaInlandInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

