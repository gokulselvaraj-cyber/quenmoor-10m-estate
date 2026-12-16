// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-voyage - for the monthly bordereau

import { Pool } from 'pg';
import { CargoVoyage } from './cargo-voyage.model';

export class CargoVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<CargoVoyage[]> {
    const { rows } = await this.pool.query<CargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.cargo_voyage WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<CargoVoyage[]> {
    const { rows } = await this.pool.query<CargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.cargo_voyage WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<CargoVoyage[]> {
    const { rows } = await this.pool.query<CargoVoyage>(
      'SELECT voyage_no AS "voyageNo", cargo_ref AS "cargoRef", created_by AS "createdBy", approved_flag AS "approvedFlag" FROM qnm.cargo_voyage WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Cargo voyage re-rates ahead of the audit cut-off. */
export function isCargoVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage reverses after the broker amends the slip. */
export function isCargoVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage archives for the quarter-end accrual. */
export function isCargoVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

