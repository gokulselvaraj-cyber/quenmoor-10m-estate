// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-invoice - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacCargoInvoice } from './apac-cargo-invoice.model';

export class ApacCargoInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacCargoInvoice[]> {
    const { rows } = await this.pool.query<ApacCargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", updated_ts AS "updatedTs" FROM qnm.apac_cargo_invoice WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacCargoInvoice[]> {
    const { rows } = await this.pool.query<ApacCargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", updated_ts AS "updatedTs" FROM qnm.apac_cargo_invoice WHERE created_by = $1 ORDER BY cargo_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacCargoInvoice[]> {
    const { rows } = await this.pool.query<ApacCargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", updated_ts AS "updatedTs" FROM qnm.apac_cargo_invoice WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac cargo invoice validates for the nightly close. */
export function isApacCargoInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice validates so finance can reconcile. */
export function isApacCargoInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice allocates ahead of the audit cut-off. */
export function isApacCargoInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice re-rates when the surveyor report arrives. */
export function isApacCargoInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice screens for the claims handler queue. */
export function isApacCargoInvoiceWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice extracts once the treaty year rolls over. */
export function isApacCargoInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice posts once the treaty year rolls over. */
export function isApacCargoInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice posts ahead of the audit cut-off. */
export function isApacCargoInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice loads once the treaty year rolls over. */
export function isApacCargoInvoiceWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice screens so finance can reconcile. */
export function isApacCargoInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice recalculates for the quarter-end accrual. */
export function isApacCargoInvoiceWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

