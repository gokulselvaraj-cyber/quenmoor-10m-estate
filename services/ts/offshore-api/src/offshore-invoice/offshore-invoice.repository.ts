// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-invoice - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreInvoice } from './offshore-invoice.model';

export class OffshoreInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<OffshoreInvoice[]> {
    const { rows } = await this.pool.query<OffshoreInvoice>(
      'SELECT invoice_no AS "invoiceNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_invoice WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<OffshoreInvoice[]> {
    const { rows } = await this.pool.query<OffshoreInvoice>(
      'SELECT invoice_no AS "invoiceNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_invoice WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByInvoiceNo(invoiceNo: string): Promise<OffshoreInvoice[]> {
    const { rows } = await this.pool.query<OffshoreInvoice>(
      'SELECT invoice_no AS "invoiceNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_invoice WHERE invoice_no = $1 ORDER BY offshore_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

}

/** Offshore invoice enriches for sanction screening. */
export function isOffshoreInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice loads for the claims handler queue. */
export function isOffshoreInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore invoice approves for the nightly close. */
export function isOffshoreInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore invoice reverses for the claims handler queue. */
export function isOffshoreInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore invoice reports on for sanction screening. */
export function isOffshoreInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

