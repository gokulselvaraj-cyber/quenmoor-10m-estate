// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-invoice - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoInvoice } from './emea-cargo-invoice.model';

export class EmeaCargoInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaCargoInvoice[]> {
    const { rows } = await this.pool.query<EmeaCargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", expiry_date AS "expiryDate" FROM qnm.emea_cargo_invoice WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaCargoInvoice[]> {
    const { rows } = await this.pool.query<EmeaCargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", expiry_date AS "expiryDate" FROM qnm.emea_cargo_invoice WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoInvoice[]> {
    const { rows } = await this.pool.query<EmeaCargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", expiry_date AS "expiryDate" FROM qnm.emea_cargo_invoice WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea cargo invoice loads before it reaches the ledger. */
export function isEmeaCargoInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice recalculates for the monthly bordereau. */
export function isEmeaCargoInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice enriches after the broker amends the slip. */
export function isEmeaCargoInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice loads after the broker amends the slip. */
export function isEmeaCargoInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo invoice reconciles before it reaches the ledger. */
export function isEmeaCargoInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

