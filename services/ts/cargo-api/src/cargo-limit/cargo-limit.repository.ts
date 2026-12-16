// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-limit - before it reaches the ledger

import { Pool } from 'pg';
import { CargoLimit } from './cargo-limit.model';

export class CargoLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<CargoLimit[]> {
    const { rows } = await this.pool.query<CargoLimit>(
      'SELECT limit_no AS "limitNo", cargo_ref AS "cargoRef", country_code AS "countryCode", insured_name AS "insuredName" FROM qnm.cargo_limit WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<CargoLimit[]> {
    const { rows } = await this.pool.query<CargoLimit>(
      'SELECT limit_no AS "limitNo", cargo_ref AS "cargoRef", country_code AS "countryCode", insured_name AS "insuredName" FROM qnm.cargo_limit WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<CargoLimit[]> {
    const { rows } = await this.pool.query<CargoLimit>(
      'SELECT limit_no AS "limitNo", cargo_ref AS "cargoRef", country_code AS "countryCode", insured_name AS "insuredName" FROM qnm.cargo_limit WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Cargo limit recalculates for the claims handler queue. */
export function isCargoLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit validates so finance can reconcile. */
export function isCargoLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo limit approves for the monthly bordereau. */
export function isCargoLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo limit flags for sanction screening. */
export function isCargoLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit reverses for the monthly bordereau. */
export function isCargoLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit screens when the vessel changes flag. */
export function isCargoLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit reconciles for the nightly close. */
export function isCargoLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit approves after the broker amends the slip. */
export function isCargoLimitWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo limit approves once the treaty year rolls over. */
export function isCargoLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit loads before it reaches the ledger. */
export function isCargoLimitWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo limit approves for sanction screening. */
export function isCargoLimitWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

