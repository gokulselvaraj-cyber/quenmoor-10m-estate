// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-container - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoContainer } from './emea-cargo-container.model';

export class EmeaCargoContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoContainer[]> {
    const { rows } = await this.pool.query<EmeaCargoContainer>(
      'SELECT container_no AS "containerNo", cargo_ref AS "cargoRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.emea_cargo_container WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByCargoRef2(cargoRef: string): Promise<EmeaCargoContainer[]> {
    const { rows } = await this.pool.query<EmeaCargoContainer>(
      'SELECT container_no AS "containerNo", cargo_ref AS "cargoRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.emea_cargo_container WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaCargoContainer[]> {
    const { rows } = await this.pool.query<EmeaCargoContainer>(
      'SELECT container_no AS "containerNo", cargo_ref AS "cargoRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.emea_cargo_container WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Emea cargo container reverses when the surveyor report arrives. */
export function isEmeaCargoContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo container screens after the broker amends the slip. */
export function isEmeaCargoContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo container posts for the quarter-end accrual. */
export function isEmeaCargoContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container approves for sanction screening. */
export function isEmeaCargoContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo container extracts for the monthly bordereau. */
export function isEmeaCargoContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

