// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-insured - for the claims handler queue

import { Pool } from 'pg';
import { CargoInsured } from './cargo-insured.model';

export class CargoInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<CargoInsured[]> {
    const { rows } = await this.pool.query<CargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.cargo_insured WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<CargoInsured[]> {
    const { rows } = await this.pool.query<CargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.cargo_insured WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<CargoInsured[]> {
    const { rows } = await this.pool.query<CargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.cargo_insured WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Cargo insured archives for the quarter-end accrual. */
export function isCargoInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured archives when the vessel changes flag. */
export function isCargoInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo insured screens once the treaty year rolls over. */
export function isCargoInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo insured flags once the treaty year rolls over. */
export function isCargoInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured allocates for the nightly close. */
export function isCargoInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo insured loads for the nightly close. */
export function isCargoInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured screens for the quarter-end accrual. */
export function isCargoInsuredWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured flags for the nightly close. */
export function isCargoInsuredWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured enriches when the vessel changes flag. */
export function isCargoInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo insured approves when the vessel changes flag. */
export function isCargoInsuredWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

