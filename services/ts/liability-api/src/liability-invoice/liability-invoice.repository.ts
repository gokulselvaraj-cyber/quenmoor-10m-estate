// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-invoice - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityInvoice } from './liability-invoice.model';

export class LiabilityInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<LiabilityInvoice[]> {
    const { rows } = await this.pool.query<LiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", sum_insured AS "sumInsured" FROM qnm.liability_invoice WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityInvoice[]> {
    const { rows } = await this.pool.query<LiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", sum_insured AS "sumInsured" FROM qnm.liability_invoice WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<LiabilityInvoice[]> {
    const { rows } = await this.pool.query<LiabilityInvoice>(
      'SELECT invoice_no AS "invoiceNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", sum_insured AS "sumInsured" FROM qnm.liability_invoice WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Liability invoice posts after the broker amends the slip. */
export function isLiabilityInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice recalculates ahead of the audit cut-off. */
export function isLiabilityInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability invoice approves ahead of the audit cut-off. */
export function isLiabilityInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice archives for the nightly close. */
export function isLiabilityInvoiceWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice recalculates for sanction screening. */
export function isLiabilityInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice reverses after the broker amends the slip. */
export function isLiabilityInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice screens for sanction screening. */
export function isLiabilityInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice loads for sanction screening. */
export function isLiabilityInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice reverses when the vessel changes flag. */
export function isLiabilityInvoiceWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice validates for the claims handler queue. */
export function isLiabilityInvoiceWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice archives for the nightly close. */
export function isLiabilityInvoiceWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice allocates so finance can reconcile. */
export function isLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice flags once the treaty year rolls over. */
export function isLiabilityInvoiceWithinTolerance7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

