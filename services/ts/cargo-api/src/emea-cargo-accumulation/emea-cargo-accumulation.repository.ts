// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-accumulation - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoAccumulation } from './emea-cargo-accumulation.model';

export class EmeaCargoAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaCargoAccumulation[]> {
    const { rows } = await this.pool.query<EmeaCargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.emea_cargo_accumulation WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoAccumulation[]> {
    const { rows } = await this.pool.query<EmeaCargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.emea_cargo_accumulation WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<EmeaCargoAccumulation[]> {
    const { rows } = await this.pool.query<EmeaCargoAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", priority AS "priority" FROM qnm.emea_cargo_accumulation WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea cargo accumulation recalculates for the nightly close. */
export function isEmeaCargoAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo accumulation recalculates for the nightly close. */
export function isEmeaCargoAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

