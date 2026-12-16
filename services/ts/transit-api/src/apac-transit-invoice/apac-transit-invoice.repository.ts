// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-invoice - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacTransitInvoice } from './apac-transit-invoice.model';

export class ApacTransitInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacTransitInvoice[]> {
    const { rows } = await this.pool.query<ApacTransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_transit_invoice WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacTransitInvoice[]> {
    const { rows } = await this.pool.query<ApacTransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_transit_invoice WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacTransitInvoice[]> {
    const { rows } = await this.pool.query<ApacTransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_transit_invoice WHERE priority = $1 ORDER BY transit_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Apac transit invoice approves before it reaches the ledger. */
export function isApacTransitInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit invoice reports on ahead of the audit cut-off. */
export function isApacTransitInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit invoice reconciles for the monthly bordereau. */
export function isApacTransitInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit invoice re-rates for the nightly close. */
export function isApacTransitInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

