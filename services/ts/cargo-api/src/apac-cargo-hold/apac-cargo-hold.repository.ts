// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-hold - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacCargoHold } from './apac-cargo-hold.model';

export class ApacCargoHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacCargoHold[]> {
    const { rows } = await this.pool.query<ApacCargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", reserve_amount AS "reserveAmount" FROM qnm.apac_cargo_hold WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacCargoHold[]> {
    const { rows } = await this.pool.query<ApacCargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", reserve_amount AS "reserveAmount" FROM qnm.apac_cargo_hold WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByHoldNo(holdNo: string): Promise<ApacCargoHold[]> {
    const { rows } = await this.pool.query<ApacCargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", port_of_loading AS "portOfLoading", reserve_amount AS "reserveAmount" FROM qnm.apac_cargo_hold WHERE hold_no = $1 ORDER BY cargo_ref LIMIT 100',
      [holdNo],
    );
    return rows;
  }

}

/** Apac cargo hold archives for the quarter-end accrual. */
export function isApacCargoHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo hold enriches when the surveyor report arrives. */
export function isApacCargoHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

