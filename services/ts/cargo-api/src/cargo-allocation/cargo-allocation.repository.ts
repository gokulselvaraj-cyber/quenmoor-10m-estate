// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-allocation - after the broker amends the slip

import { Pool } from 'pg';
import { CargoAllocation } from './cargo-allocation.model';

export class CargoAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<CargoAllocation[]> {
    const { rows } = await this.pool.query<CargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.cargo_allocation WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<CargoAllocation[]> {
    const { rows } = await this.pool.query<CargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.cargo_allocation WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<CargoAllocation[]> {
    const { rows } = await this.pool.query<CargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.cargo_allocation WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Cargo allocation approves after the broker amends the slip. */
export function isCargoAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation approves for sanction screening. */
export function isCargoAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation screens so finance can reconcile. */
export function isCargoAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation enriches before it reaches the ledger. */
export function isCargoAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation archives before it reaches the ledger. */
export function isCargoAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation recalculates for the quarter-end accrual. */
export function isCargoAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation flags when the surveyor report arrives. */
export function isCargoAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation re-rates once the treaty year rolls over. */
export function isCargoAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

