// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exclusion - when the vessel changes flag

import { Pool } from 'pg';
import { CargoExclusion } from './cargo-exclusion.model';

export class CargoExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<CargoExclusion[]> {
    const { rows } = await this.pool.query<CargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.cargo_exclusion WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<CargoExclusion[]> {
    const { rows } = await this.pool.query<CargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.cargo_exclusion WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoExclusion[]> {
    const { rows } = await this.pool.query<CargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", created_ts AS "createdTs" FROM qnm.cargo_exclusion WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Cargo exclusion reverses for the monthly bordereau. */
export function isCargoExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exclusion archives before it reaches the ledger. */
export function isCargoExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exclusion reconciles ahead of the audit cut-off. */
export function isCargoExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion approves once the treaty year rolls over. */
export function isCargoExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exclusion posts for the claims handler queue. */
export function isCargoExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion loads when the surveyor report arrives. */
export function isCargoExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion allocates for the claims handler queue. */
export function isCargoExclusionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion posts for the claims handler queue. */
export function isCargoExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion allocates for the nightly close. */
export function isCargoExclusionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion reconciles ahead of the audit cut-off. */
export function isCargoExclusionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

