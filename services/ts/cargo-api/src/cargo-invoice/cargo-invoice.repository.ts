// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-invoice - ahead of the audit cut-off

import { Pool } from 'pg';
import { CargoInvoice } from './cargo-invoice.model';

export class CargoInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByInvoiceNo(invoiceNo: string): Promise<CargoInvoice[]> {
    const { rows } = await this.pool.query<CargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", priority AS "priority" FROM qnm.cargo_invoice WHERE invoice_no = $1 ORDER BY cargo_ref LIMIT 500',
      [invoiceNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<CargoInvoice[]> {
    const { rows } = await this.pool.query<CargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", priority AS "priority" FROM qnm.cargo_invoice WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<CargoInvoice[]> {
    const { rows } = await this.pool.query<CargoInvoice>(
      'SELECT invoice_no AS "invoiceNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", priority AS "priority" FROM qnm.cargo_invoice WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Cargo invoice posts for the monthly bordereau. */
export function isCargoInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo invoice reports on so finance can reconcile. */
export function isCargoInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice posts so finance can reconcile. */
export function isCargoInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice enriches before it reaches the ledger. */
export function isCargoInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo invoice reconciles ahead of the audit cut-off. */
export function isCargoInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo invoice screens once the treaty year rolls over. */
export function isCargoInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice approves for the quarter-end accrual. */
export function isCargoInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo invoice extracts before it reaches the ledger. */
export function isCargoInvoiceWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo invoice reports on for sanction screening. */
export function isCargoInvoiceWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo invoice loads for the nightly close. */
export function isCargoInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo invoice approves for the nightly close. */
export function isCargoInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

