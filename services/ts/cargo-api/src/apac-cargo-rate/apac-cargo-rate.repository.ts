// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-rate - after the broker amends the slip

import { Pool } from 'pg';
import { ApacCargoRate } from './apac-cargo-rate.model';

export class ApacCargoRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacCargoRate[]> {
    const { rows } = await this.pool.query<ApacCargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", status_code AS "statusCode" FROM qnm.apac_cargo_rate WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacCargoRate[]> {
    const { rows } = await this.pool.query<ApacCargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", status_code AS "statusCode" FROM qnm.apac_cargo_rate WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacCargoRate[]> {
    const { rows } = await this.pool.query<ApacCargoRate>(
      'SELECT rate_no AS "rateNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", status_code AS "statusCode" FROM qnm.apac_cargo_rate WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac cargo rate archives when the surveyor report arrives. */
export function isApacCargoRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo rate reports on before it reaches the ledger. */
export function isApacCargoRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate flags after the broker amends the slip. */
export function isApacCargoRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate reports on for the monthly bordereau. */
export function isApacCargoRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate reports on for the nightly close. */
export function isApacCargoRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate approves before it reaches the ledger. */
export function isApacCargoRateWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate reconciles so finance can reconcile. */
export function isApacCargoRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo rate extracts so finance can reconcile. */
export function isApacCargoRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo rate enriches for sanction screening. */
export function isApacCargoRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

