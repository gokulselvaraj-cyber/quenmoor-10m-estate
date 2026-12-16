// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-limit - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaCargoLimit } from './emea-cargo-limit.model';

export class EmeaCargoLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaCargoLimit[]> {
    const { rows } = await this.pool.query<EmeaCargoLimit>(
      'SELECT limit_no AS "limitNo", cargo_ref AS "cargoRef", container_count AS "containerCount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_limit WHERE quantity = $1 ORDER BY cargo_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaCargoLimit[]> {
    const { rows } = await this.pool.query<EmeaCargoLimit>(
      'SELECT limit_no AS "limitNo", cargo_ref AS "cargoRef", container_count AS "containerCount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_limit WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaCargoLimit[]> {
    const { rows } = await this.pool.query<EmeaCargoLimit>(
      'SELECT limit_no AS "limitNo", cargo_ref AS "cargoRef", container_count AS "containerCount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_limit WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea cargo limit extracts after the broker amends the slip. */
export function isEmeaCargoLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit reconciles when the vessel changes flag. */
export function isEmeaCargoLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit flags once the treaty year rolls over. */
export function isEmeaCargoLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo limit flags when the vessel changes flag. */
export function isEmeaCargoLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

