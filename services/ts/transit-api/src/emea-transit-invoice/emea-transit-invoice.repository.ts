// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-invoice - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitInvoice } from './emea-transit-invoice.model';

export class EmeaTransitInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaTransitInvoice[]> {
    const { rows } = await this.pool.query<EmeaTransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", container_count AS "containerCount" FROM qnm.emea_transit_invoice WHERE container_count = $1 ORDER BY transit_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaTransitInvoice[]> {
    const { rows } = await this.pool.query<EmeaTransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", container_count AS "containerCount" FROM qnm.emea_transit_invoice WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaTransitInvoice[]> {
    const { rows } = await this.pool.query<EmeaTransitInvoice>(
      'SELECT invoice_no AS "invoiceNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", container_count AS "containerCount" FROM qnm.emea_transit_invoice WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea transit invoice reconciles before it reaches the ledger. */
export function isEmeaTransitInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice approves for the monthly bordereau. */
export function isEmeaTransitInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice recalculates for sanction screening. */
export function isEmeaTransitInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice reports on after the broker amends the slip. */
export function isEmeaTransitInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice reverses ahead of the audit cut-off. */
export function isEmeaTransitInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice enriches when the surveyor report arrives. */
export function isEmeaTransitInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice posts for sanction screening. */
export function isEmeaTransitInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice loads once the treaty year rolls over. */
export function isEmeaTransitInvoiceWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice validates for the claims handler queue. */
export function isEmeaTransitInvoiceWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice re-rates when the vessel changes flag. */
export function isEmeaTransitInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice screens for the quarter-end accrual. */
export function isEmeaTransitInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice reverses ahead of the audit cut-off. */
export function isEmeaTransitInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice reverses for the claims handler queue. */
export function isEmeaTransitInvoiceWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

