// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-invoice - before it reaches the ledger

import { Pool } from 'pg';
import { ApacReinsuranceInvoice } from './apac-reinsurance-invoice.model';

export class ApacReinsuranceInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInvoiceNo(invoiceNo: string): Promise<ApacReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<ApacReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_reinsurance_invoice WHERE invoice_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<ApacReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_reinsurance_invoice WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<ApacReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", container_count AS "containerCount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_reinsurance_invoice WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Apac reinsurance invoice reconciles when the surveyor report arrives. */
export function isApacReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice screens for sanction screening. */
export function isApacReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice loads when the surveyor report arrives. */
export function isApacReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice posts when the vessel changes flag. */
export function isApacReinsuranceInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice loads for the nightly close. */
export function isApacReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice enriches for the claims handler queue. */
export function isApacReinsuranceInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

