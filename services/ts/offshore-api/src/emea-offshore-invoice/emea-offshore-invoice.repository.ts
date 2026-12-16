// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-invoice - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaOffshoreInvoice } from './emea-offshore-invoice.model';

export class EmeaOffshoreInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaOffshoreInvoice[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInvoice>(
      'SELECT invoice_no AS "invoiceNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", voyage_ref AS "voyageRef" FROM qnm.emea_offshore_invoice WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<EmeaOffshoreInvoice[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInvoice>(
      'SELECT invoice_no AS "invoiceNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", voyage_ref AS "voyageRef" FROM qnm.emea_offshore_invoice WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreInvoice[]> {
    const { rows } = await this.pool.query<EmeaOffshoreInvoice>(
      'SELECT invoice_no AS "invoiceNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", voyage_ref AS "voyageRef" FROM qnm.emea_offshore_invoice WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore invoice validates after the broker amends the slip. */
export function isEmeaOffshoreInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice flags for the nightly close. */
export function isEmeaOffshoreInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice validates for the claims handler queue. */
export function isEmeaOffshoreInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice validates for the claims handler queue. */
export function isEmeaOffshoreInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice allocates for sanction screening. */
export function isEmeaOffshoreInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reverses when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice approves ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reverses for sanction screening. */
export function isEmeaOffshoreInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice flags for the monthly bordereau. */
export function isEmeaOffshoreInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice re-rates when the surveyor report arrives. */
export function isEmeaOffshoreInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reports on when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice loads after the broker amends the slip. */
export function isEmeaOffshoreInvoiceWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

