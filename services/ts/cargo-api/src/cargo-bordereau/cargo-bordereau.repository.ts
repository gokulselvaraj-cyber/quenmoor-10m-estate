// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-bordereau - after the broker amends the slip

import { Pool } from 'pg';
import { CargoBordereau } from './cargo-bordereau.model';

export class CargoBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<CargoBordereau[]> {
    const { rows } = await this.pool.query<CargoBordereau>(
      'SELECT bordereau_no AS "bordereauNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", status_code AS "statusCode" FROM qnm.cargo_bordereau WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoBordereau[]> {
    const { rows } = await this.pool.query<CargoBordereau>(
      'SELECT bordereau_no AS "bordereauNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", status_code AS "statusCode" FROM qnm.cargo_bordereau WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<CargoBordereau[]> {
    const { rows } = await this.pool.query<CargoBordereau>(
      'SELECT bordereau_no AS "bordereauNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", status_code AS "statusCode" FROM qnm.cargo_bordereau WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Cargo bordereau reverses for sanction screening. */
export function isCargoBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau re-rates for the claims handler queue. */
export function isCargoBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau posts after the broker amends the slip. */
export function isCargoBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau recalculates for sanction screening. */
export function isCargoBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau screens ahead of the audit cut-off. */
export function isCargoBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

