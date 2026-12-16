// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-warranty - when the vessel changes flag

import { Pool } from 'pg';
import { CargoWarranty } from './cargo-warranty.model';

export class CargoWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<CargoWarranty[]> {
    const { rows } = await this.pool.query<CargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.cargo_warranty WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<CargoWarranty[]> {
    const { rows } = await this.pool.query<CargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.cargo_warranty WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<CargoWarranty[]> {
    const { rows } = await this.pool.query<CargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.cargo_warranty WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Cargo warranty extracts for the quarter-end accrual. */
export function isCargoWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo warranty allocates for the claims handler queue. */
export function isCargoWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty recalculates ahead of the audit cut-off. */
export function isCargoWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty recalculates once the treaty year rolls over. */
export function isCargoWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo warranty allocates for the claims handler queue. */
export function isCargoWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty reconciles for the monthly bordereau. */
export function isCargoWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo warranty archives for sanction screening. */
export function isCargoWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo warranty approves after the broker amends the slip. */
export function isCargoWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo warranty approves when the surveyor report arrives. */
export function isCargoWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

