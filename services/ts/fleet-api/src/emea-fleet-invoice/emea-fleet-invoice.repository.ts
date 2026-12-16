// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-invoice - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaFleetInvoice } from './emea-fleet-invoice.model';

export class EmeaFleetInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInvoiceNo(invoiceNo: string): Promise<EmeaFleetInvoice[]> {
    const { rows } = await this.pool.query<EmeaFleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_invoice WHERE invoice_no = $1 ORDER BY fleet_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaFleetInvoice[]> {
    const { rows } = await this.pool.query<EmeaFleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_invoice WHERE line_count = $1 ORDER BY fleet_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaFleetInvoice[]> {
    const { rows } = await this.pool.query<EmeaFleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_invoice WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea fleet invoice recalculates once the treaty year rolls over. */
export function isEmeaFleetInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice posts when the surveyor report arrives. */
export function isEmeaFleetInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice flags so finance can reconcile. */
export function isEmeaFleetInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice reports on for the claims handler queue. */
export function isEmeaFleetInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice screens ahead of the audit cut-off. */
export function isEmeaFleetInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice screens after the broker amends the slip. */
export function isEmeaFleetInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice enriches for the nightly close. */
export function isEmeaFleetInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet invoice approves ahead of the audit cut-off. */
export function isEmeaFleetInvoiceWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

