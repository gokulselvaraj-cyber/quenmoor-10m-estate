// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-reserve - for the monthly bordereau

import { Pool } from 'pg';
import { ApacCargoReserve } from './apac-cargo-reserve.model';

export class ApacCargoReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacCargoReserve[]> {
    const { rows } = await this.pool.query<ApacCargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", tax_amount AS "taxAmount" FROM qnm.apac_cargo_reserve WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacCargoReserve[]> {
    const { rows } = await this.pool.query<ApacCargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", tax_amount AS "taxAmount" FROM qnm.apac_cargo_reserve WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacCargoReserve[]> {
    const { rows } = await this.pool.query<ApacCargoReserve>(
      'SELECT reserve_no AS "reserveNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", tax_amount AS "taxAmount" FROM qnm.apac_cargo_reserve WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac cargo reserve posts after the broker amends the slip. */
export function isApacCargoReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve reconciles ahead of the audit cut-off. */
export function isApacCargoReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve validates ahead of the audit cut-off. */
export function isApacCargoReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve flags once the treaty year rolls over. */
export function isApacCargoReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve archives for sanction screening. */
export function isApacCargoReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve approves for the monthly bordereau. */
export function isApacCargoReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve re-rates ahead of the audit cut-off. */
export function isApacCargoReserveWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo reserve recalculates once the treaty year rolls over. */
export function isApacCargoReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

