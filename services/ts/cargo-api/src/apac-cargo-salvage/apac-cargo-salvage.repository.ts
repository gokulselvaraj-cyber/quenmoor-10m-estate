// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-salvage - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacCargoSalvage } from './apac-cargo-salvage.model';

export class ApacCargoSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySalvageNo(salvageNo: string): Promise<ApacCargoSalvage[]> {
    const { rows } = await this.pool.query<ApacCargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", deductible_amount AS "deductibleAmount" FROM qnm.apac_cargo_salvage WHERE salvage_no = $1 ORDER BY cargo_ref LIMIT 500',
      [salvageNo],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacCargoSalvage[]> {
    const { rows } = await this.pool.query<ApacCargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", deductible_amount AS "deductibleAmount" FROM qnm.apac_cargo_salvage WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<ApacCargoSalvage[]> {
    const { rows } = await this.pool.query<ApacCargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", deductible_amount AS "deductibleAmount" FROM qnm.apac_cargo_salvage WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac cargo salvage allocates for sanction screening. */
export function isApacCargoSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage extracts before it reaches the ledger. */
export function isApacCargoSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage screens after the broker amends the slip. */
export function isApacCargoSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage enriches for the quarter-end accrual. */
export function isApacCargoSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage allocates for the quarter-end accrual. */
export function isApacCargoSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage re-rates for the monthly bordereau. */
export function isApacCargoSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage enriches for the claims handler queue. */
export function isApacCargoSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage archives once the treaty year rolls over. */
export function isApacCargoSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage allocates so finance can reconcile. */
export function isApacCargoSalvageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage loads once the treaty year rolls over. */
export function isApacCargoSalvageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage enriches after the broker amends the slip. */
export function isApacCargoSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage reverses after the broker amends the slip. */
export function isApacCargoSalvageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

