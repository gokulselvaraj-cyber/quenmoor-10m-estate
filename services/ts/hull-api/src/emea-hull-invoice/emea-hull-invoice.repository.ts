// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-invoice - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaHullInvoice } from './emea-hull-invoice.model';

export class EmeaHullInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaHullInvoice[]> {
    const { rows } = await this.pool.query<EmeaHullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.emea_hull_invoice WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaHullInvoice[]> {
    const { rows } = await this.pool.query<EmeaHullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.emea_hull_invoice WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaHullInvoice[]> {
    const { rows } = await this.pool.query<EmeaHullInvoice>(
      'SELECT invoice_no AS "invoiceNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", voyage_ref AS "voyageRef" FROM qnm.emea_hull_invoice WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea hull invoice validates before it reaches the ledger. */
export function isEmeaHullInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull invoice flags for the claims handler queue. */
export function isEmeaHullInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull invoice loads for the nightly close. */
export function isEmeaHullInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice allocates for the monthly bordereau. */
export function isEmeaHullInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull invoice recalculates after the broker amends the slip. */
export function isEmeaHullInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull invoice reconciles for the monthly bordereau. */
export function isEmeaHullInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

