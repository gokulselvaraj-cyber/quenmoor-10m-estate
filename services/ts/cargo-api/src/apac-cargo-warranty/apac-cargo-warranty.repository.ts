// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-warranty - before it reaches the ledger

import { Pool } from 'pg';
import { ApacCargoWarranty } from './apac-cargo-warranty.model';

export class ApacCargoWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacCargoWarranty[]> {
    const { rows } = await this.pool.query<ApacCargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.apac_cargo_warranty WHERE created_by = $1 ORDER BY cargo_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<ApacCargoWarranty[]> {
    const { rows } = await this.pool.query<ApacCargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.apac_cargo_warranty WHERE created_by = $1 ORDER BY cargo_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacCargoWarranty[]> {
    const { rows } = await this.pool.query<ApacCargoWarranty>(
      'SELECT warranty_no AS "warrantyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.apac_cargo_warranty WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac cargo warranty flags for the quarter-end accrual. */
export function isApacCargoWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty approves once the treaty year rolls over. */
export function isApacCargoWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty enriches after the broker amends the slip. */
export function isApacCargoWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty posts before it reaches the ledger. */
export function isApacCargoWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty reconciles for the quarter-end accrual. */
export function isApacCargoWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty reconciles ahead of the audit cut-off. */
export function isApacCargoWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty screens once the treaty year rolls over. */
export function isApacCargoWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

