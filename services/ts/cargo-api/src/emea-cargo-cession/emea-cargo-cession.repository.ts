// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-cession - so finance can reconcile

import { Pool } from 'pg';
import { EmeaCargoCession } from './emea-cargo-cession.model';

export class EmeaCargoCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaCargoCession[]> {
    const { rows } = await this.pool.query<EmeaCargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.emea_cargo_cession WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoCession[]> {
    const { rows } = await this.pool.query<EmeaCargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.emea_cargo_cession WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaCargoCession[]> {
    const { rows } = await this.pool.query<EmeaCargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.emea_cargo_cession WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea cargo cession approves so finance can reconcile. */
export function isEmeaCargoCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cession allocates so finance can reconcile. */
export function isEmeaCargoCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cession recalculates before it reaches the ledger. */
export function isEmeaCargoCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cession allocates for the nightly close. */
export function isEmeaCargoCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cession reverses after the broker amends the slip. */
export function isEmeaCargoCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

