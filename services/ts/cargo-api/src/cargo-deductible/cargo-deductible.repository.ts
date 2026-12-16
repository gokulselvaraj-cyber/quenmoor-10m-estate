// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-deductible - after the broker amends the slip

import { Pool } from 'pg';
import { CargoDeductible } from './cargo-deductible.model';

export class CargoDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<CargoDeductible[]> {
    const { rows } = await this.pool.query<CargoDeductible>(
      'SELECT deductible_no AS "deductibleNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", created_by AS "createdBy" FROM qnm.cargo_deductible WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<CargoDeductible[]> {
    const { rows } = await this.pool.query<CargoDeductible>(
      'SELECT deductible_no AS "deductibleNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", created_by AS "createdBy" FROM qnm.cargo_deductible WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoDeductible[]> {
    const { rows } = await this.pool.query<CargoDeductible>(
      'SELECT deductible_no AS "deductibleNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", created_by AS "createdBy" FROM qnm.cargo_deductible WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

}

/** Cargo deductible enriches so finance can reconcile. */
export function isCargoDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo deductible extracts for the monthly bordereau. */
export function isCargoDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo deductible posts ahead of the audit cut-off. */
export function isCargoDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible reconciles ahead of the audit cut-off. */
export function isCargoDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

