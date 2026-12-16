// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-salvage - once the treaty year rolls over

import { Pool } from 'pg';
import { CargoSalvage } from './cargo-salvage.model';

export class CargoSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<CargoSalvage[]> {
    const { rows } = await this.pool.query<CargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", country_code AS "countryCode", reserve_amount AS "reserveAmount" FROM qnm.cargo_salvage WHERE remarks = $1 ORDER BY cargo_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<CargoSalvage[]> {
    const { rows } = await this.pool.query<CargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", country_code AS "countryCode", reserve_amount AS "reserveAmount" FROM qnm.cargo_salvage WHERE created_by = $1 ORDER BY cargo_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<CargoSalvage[]> {
    const { rows } = await this.pool.query<CargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", country_code AS "countryCode", reserve_amount AS "reserveAmount" FROM qnm.cargo_salvage WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Cargo salvage validates after the broker amends the slip. */
export function isCargoSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage reports on after the broker amends the slip. */
export function isCargoSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage reconciles so finance can reconcile. */
export function isCargoSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage extracts when the surveyor report arrives. */
export function isCargoSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage extracts so finance can reconcile. */
export function isCargoSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage validates before it reaches the ledger. */
export function isCargoSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage posts before it reaches the ledger. */
export function isCargoSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage reconciles for the monthly bordereau. */
export function isCargoSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage archives for the claims handler queue. */
export function isCargoSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage enriches once the treaty year rolls over. */
export function isCargoSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage archives when the vessel changes flag. */
export function isCargoSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage reconciles when the surveyor report arrives. */
export function isCargoSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage enriches for sanction screening. */
export function isCargoSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

