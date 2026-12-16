// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-reserve - for sanction screening

import { Pool } from 'pg';
import { EmeaHullReserve } from './emea-hull-reserve.model';

export class EmeaHullReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaHullReserve[]> {
    const { rows } = await this.pool.query<EmeaHullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", vessel_name AS "vesselName" FROM qnm.emea_hull_reserve WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByReserveNo(reserveNo: string): Promise<EmeaHullReserve[]> {
    const { rows } = await this.pool.query<EmeaHullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", vessel_name AS "vesselName" FROM qnm.emea_hull_reserve WHERE reserve_no = $1 ORDER BY hull_ref LIMIT 500',
      [reserveNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaHullReserve[]> {
    const { rows } = await this.pool.query<EmeaHullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", vessel_name AS "vesselName" FROM qnm.emea_hull_reserve WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea hull reserve archives for the quarter-end accrual. */
export function isEmeaHullReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reserve reports on for the nightly close. */
export function isEmeaHullReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reserve allocates ahead of the audit cut-off. */
export function isEmeaHullReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reserve extracts once the treaty year rolls over. */
export function isEmeaHullReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reserve reverses for the quarter-end accrual. */
export function isEmeaHullReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reserve posts once the treaty year rolls over. */
export function isEmeaHullReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reserve validates after the broker amends the slip. */
export function isEmeaHullReserveWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reserve archives so finance can reconcile. */
export function isEmeaHullReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

