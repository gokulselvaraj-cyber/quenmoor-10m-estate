// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-accumulation - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacInlandAccumulation } from './apac-inland-accumulation.model';

export class ApacInlandAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacInlandAccumulation[]> {
    const { rows } = await this.pool.query<ApacInlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", net_amount AS "netAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_inland_accumulation WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacInlandAccumulation[]> {
    const { rows } = await this.pool.query<ApacInlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", net_amount AS "netAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_inland_accumulation WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacInlandAccumulation[]> {
    const { rows } = await this.pool.query<ApacInlandAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", inland_ref AS "inlandRef", net_amount AS "netAmount", deductible_amount AS "deductibleAmount" FROM qnm.apac_inland_accumulation WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac inland accumulation extracts for the monthly bordereau. */
export function isApacInlandAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation validates when the vessel changes flag. */
export function isApacInlandAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation reports on for the monthly bordereau. */
export function isApacInlandAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

