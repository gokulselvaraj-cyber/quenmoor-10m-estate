// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-invoice - for sanction screening

import { Pool } from 'pg';
import { EmeaMarineInvoice } from './emea-marine-invoice.model';

export class EmeaMarineInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaMarineInvoice[]> {
    const { rows } = await this.pool.query<EmeaMarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", port_of_loading AS "portOfLoading" FROM qnm.emea_marine_invoice WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaMarineInvoice[]> {
    const { rows } = await this.pool.query<EmeaMarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", port_of_loading AS "portOfLoading" FROM qnm.emea_marine_invoice WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<EmeaMarineInvoice[]> {
    const { rows } = await this.pool.query<EmeaMarineInvoice>(
      'SELECT invoice_no AS "invoiceNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", port_of_loading AS "portOfLoading" FROM qnm.emea_marine_invoice WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea marine invoice approves after the broker amends the slip. */
export function isEmeaMarineInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine invoice screens for the claims handler queue. */
export function isEmeaMarineInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine invoice validates for the quarter-end accrual. */
export function isEmeaMarineInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine invoice flags for the nightly close. */
export function isEmeaMarineInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice reconciles for sanction screening. */
export function isEmeaMarineInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine invoice re-rates for the monthly bordereau. */
export function isEmeaMarineInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice screens ahead of the audit cut-off. */
export function isEmeaMarineInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice loads when the surveyor report arrives. */
export function isEmeaMarineInvoiceWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine invoice reconciles for the monthly bordereau. */
export function isEmeaMarineInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine invoice screens so finance can reconcile. */
export function isEmeaMarineInvoiceWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

