// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-rate - after the broker amends the slip

import { Pool } from 'pg';
import { CargoRate } from './cargo-rate.model';

export class CargoRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<CargoRate[]> {
    const { rows } = await this.pool.query<CargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", sum_insured AS "sumInsured" FROM qnm.cargo_rate WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<CargoRate[]> {
    const { rows } = await this.pool.query<CargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", sum_insured AS "sumInsured" FROM qnm.cargo_rate WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<CargoRate[]> {
    const { rows } = await this.pool.query<CargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", sum_insured AS "sumInsured" FROM qnm.cargo_rate WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Cargo rate validates so finance can reconcile. */
export function isCargoRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate extracts for the claims handler queue. */
export function isCargoRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo rate validates for the quarter-end accrual. */
export function isCargoRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate validates for sanction screening. */
export function isCargoRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

