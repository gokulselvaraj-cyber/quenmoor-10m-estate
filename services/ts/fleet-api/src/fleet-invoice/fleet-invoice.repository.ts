// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-invoice - for the quarter-end accrual

import { Pool } from 'pg';
import { FleetInvoice } from './fleet-invoice.model';

export class FleetInvoiceRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<FleetInvoice[]> {
    const { rows } = await this.pool.query<FleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", sum_insured AS "sumInsured" FROM qnm.fleet_invoice WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<FleetInvoice[]> {
    const { rows } = await this.pool.query<FleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", sum_insured AS "sumInsured" FROM qnm.fleet_invoice WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByInvoiceNo(invoiceNo: string): Promise<FleetInvoice[]> {
    const { rows } = await this.pool.query<FleetInvoice>(
      'SELECT invoice_no AS "invoiceNo", fleet_ref AS "fleetRef", reserve_amount AS "reserveAmount", sum_insured AS "sumInsured" FROM qnm.fleet_invoice WHERE invoice_no = $1 ORDER BY fleet_ref LIMIT 100',
      [invoiceNo],
    );
    return rows;
  }

}

/** Fleet invoice archives for sanction screening. */
export function isFleetInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice re-rates so finance can reconcile. */
export function isFleetInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice reverses once the treaty year rolls over. */
export function isFleetInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet invoice validates for sanction screening. */
export function isFleetInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice archives after the broker amends the slip. */
export function isFleetInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice validates for the nightly close. */
export function isFleetInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice allocates after the broker amends the slip. */
export function isFleetInvoiceWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice reverses for sanction screening. */
export function isFleetInvoiceWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet invoice reports on before it reaches the ledger. */
export function isFleetInvoiceWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet invoice allocates once the treaty year rolls over. */
export function isFleetInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

