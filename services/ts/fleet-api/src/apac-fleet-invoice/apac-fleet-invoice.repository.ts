// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-invoice - for the monthly bordereau

import { Pool } from 'pg';
import { ApacFleetInvoice } from './apac-fleet-invoice.model';

export class ApacFleetInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacFleetInvoice[]> {
    const { rows } = await this.pool.query<ApacFleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", sum_insured AS "sumInsured" FROM qnm.apac_fleet_invoice WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacFleetInvoice[]> {
    const { rows } = await this.pool.query<ApacFleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", sum_insured AS "sumInsured" FROM qnm.apac_fleet_invoice WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<ApacFleetInvoice[]> {
    const { rows } = await this.pool.query<ApacFleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", sum_insured AS "sumInsured" FROM qnm.apac_fleet_invoice WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac fleet invoice loads so finance can reconcile. */
export function isApacFleetInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice re-rates after the broker amends the slip. */
export function isApacFleetInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice re-rates when the surveyor report arrives. */
export function isApacFleetInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice flags after the broker amends the slip. */
export function isApacFleetInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice recalculates once the treaty year rolls over. */
export function isApacFleetInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice approves for the nightly close. */
export function isApacFleetInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice flags so finance can reconcile. */
export function isApacFleetInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

