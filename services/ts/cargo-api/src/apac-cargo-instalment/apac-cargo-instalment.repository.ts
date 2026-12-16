// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-instalment - for the nightly close

import { Pool } from 'pg';
import { ApacCargoInstalment } from './apac-cargo-instalment.model';

export class ApacCargoInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacCargoInstalment[]> {
    const { rows } = await this.pool.query<ApacCargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", currency_code AS "currencyCode", rate_pct AS "ratePct" FROM qnm.apac_cargo_instalment WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<ApacCargoInstalment[]> {
    const { rows } = await this.pool.query<ApacCargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", currency_code AS "currencyCode", rate_pct AS "ratePct" FROM qnm.apac_cargo_instalment WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacCargoInstalment[]> {
    const { rows } = await this.pool.query<ApacCargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", currency_code AS "currencyCode", rate_pct AS "ratePct" FROM qnm.apac_cargo_instalment WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac cargo instalment re-rates for the quarter-end accrual. */
export function isApacCargoInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment reports on when the vessel changes flag. */
export function isApacCargoInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment archives for the monthly bordereau. */
export function isApacCargoInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment enriches after the broker amends the slip. */
export function isApacCargoInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment loads when the vessel changes flag. */
export function isApacCargoInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment screens for the claims handler queue. */
export function isApacCargoInstalmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment approves before it reaches the ledger. */
export function isApacCargoInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

