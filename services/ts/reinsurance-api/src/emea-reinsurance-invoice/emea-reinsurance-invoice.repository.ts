// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-invoice - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaReinsuranceInvoice } from './emea-reinsurance-invoice.model';

export class EmeaReinsuranceInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", voyage_ref AS "voyageRef" FROM qnm.emea_reinsurance_invoice WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", voyage_ref AS "voyageRef" FROM qnm.emea_reinsurance_invoice WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByInvoiceNo(invoiceNo: string): Promise<EmeaReinsuranceInvoice[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInvoice>(
      'SELECT invoice_no AS "invoiceNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", voyage_ref AS "voyageRef" FROM qnm.emea_reinsurance_invoice WHERE invoice_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

}

/** Emea reinsurance invoice approves once the treaty year rolls over. */
export function isEmeaReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice approves for the claims handler queue. */
export function isEmeaReinsuranceInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice posts when the vessel changes flag. */
export function isEmeaReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice flags once the treaty year rolls over. */
export function isEmeaReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice extracts for the quarter-end accrual. */
export function isEmeaReinsuranceInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice enriches for the claims handler queue. */
export function isEmeaReinsuranceInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceInvoiceWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice screens ahead of the audit cut-off. */
export function isEmeaReinsuranceInvoiceWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice approves when the surveyor report arrives. */
export function isEmeaReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice re-rates for the nightly close. */
export function isEmeaReinsuranceInvoiceWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reverses so finance can reconcile. */
export function isEmeaReinsuranceInvoiceWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice enriches for sanction screening. */
export function isEmeaReinsuranceInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

