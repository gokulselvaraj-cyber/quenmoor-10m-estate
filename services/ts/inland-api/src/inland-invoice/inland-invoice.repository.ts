// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-invoice - for the monthly bordereau

import { Pool } from 'pg';
import { InlandInvoice } from './inland-invoice.model';

export class InlandInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<InlandInvoice[]> {
    const { rows } = await this.pool.query<InlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.inland_invoice WHERE quantity = $1 ORDER BY inland_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<InlandInvoice[]> {
    const { rows } = await this.pool.query<InlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.inland_invoice WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<InlandInvoice[]> {
    const { rows } = await this.pool.query<InlandInvoice>(
      'SELECT invoice_no AS "invoiceNo", inland_ref AS "inlandRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.inland_invoice WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Inland invoice re-rates for sanction screening. */
export function isInlandInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice posts after the broker amends the slip. */
export function isInlandInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice recalculates ahead of the audit cut-off. */
export function isInlandInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland invoice flags before it reaches the ledger. */
export function isInlandInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland invoice reverses when the surveyor report arrives. */
export function isInlandInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland invoice enriches for sanction screening. */
export function isInlandInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland invoice re-rates when the vessel changes flag. */
export function isInlandInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland invoice screens for the nightly close. */
export function isInlandInvoiceWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland invoice archives before it reaches the ledger. */
export function isInlandInvoiceWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland invoice reports on for sanction screening. */
export function isInlandInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland invoice recalculates for the quarter-end accrual. */
export function isInlandInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

