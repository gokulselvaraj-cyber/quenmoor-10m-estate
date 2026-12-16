// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-excess - for the monthly bordereau

import { Pool } from 'pg';
import { ApacCargoExcess } from './apac-cargo-excess.model';

export class ApacCargoExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<ApacCargoExcess[]> {
    const { rows } = await this.pool.query<ApacCargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", created_by AS "createdBy" FROM qnm.apac_cargo_excess WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacCargoExcess[]> {
    const { rows } = await this.pool.query<ApacCargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", created_by AS "createdBy" FROM qnm.apac_cargo_excess WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacCargoExcess[]> {
    const { rows } = await this.pool.query<ApacCargoExcess>(
      'SELECT excess_no AS "excessNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", created_by AS "createdBy" FROM qnm.apac_cargo_excess WHERE priority = $1 ORDER BY cargo_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac cargo excess extracts for the quarter-end accrual. */
export function isApacCargoExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess validates when the surveyor report arrives. */
export function isApacCargoExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo excess reconciles when the surveyor report arrives. */
export function isApacCargoExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess reports on for the quarter-end accrual. */
export function isApacCargoExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess allocates when the vessel changes flag. */
export function isApacCargoExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

