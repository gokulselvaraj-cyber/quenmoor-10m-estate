// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-invoice - once the treaty year rolls over

import { Pool } from 'pg';
import { HullInvoice } from './hull-invoice.model';

export class HullInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullInvoice[]> {
    const { rows } = await this.pool.query<HullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.hull_invoice WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<HullInvoice[]> {
    const { rows } = await this.pool.query<HullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.hull_invoice WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<HullInvoice[]> {
    const { rows } = await this.pool.query<HullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.hull_invoice WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Hull invoice flags once the treaty year rolls over. */
export function isHullInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull invoice reports on once the treaty year rolls over. */
export function isHullInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice reports on for the nightly close. */
export function isHullInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice reconciles so finance can reconcile. */
export function isHullInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull invoice reports on once the treaty year rolls over. */
export function isHullInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull invoice extracts for the nightly close. */
export function isHullInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice reports on for the nightly close. */
export function isHullInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice allocates for sanction screening. */
export function isHullInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull invoice reconciles ahead of the audit cut-off. */
export function isHullInvoiceWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull invoice extracts for sanction screening. */
export function isHullInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

