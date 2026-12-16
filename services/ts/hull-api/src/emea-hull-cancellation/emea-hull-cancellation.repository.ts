// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-cancellation - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaHullCancellation } from './emea-hull-cancellation.model';

export class EmeaHullCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaHullCancellation[]> {
    const { rows } = await this.pool.query<EmeaHullCancellation>(
      'SELECT cancellation_no AS "cancellationNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", peril_code AS "perilCode" FROM qnm.emea_hull_cancellation WHERE container_count = $1 ORDER BY hull_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaHullCancellation[]> {
    const { rows } = await this.pool.query<EmeaHullCancellation>(
      'SELECT cancellation_no AS "cancellationNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", peril_code AS "perilCode" FROM qnm.emea_hull_cancellation WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaHullCancellation[]> {
    const { rows } = await this.pool.query<EmeaHullCancellation>(
      'SELECT cancellation_no AS "cancellationNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", peril_code AS "perilCode" FROM qnm.emea_hull_cancellation WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea hull cancellation reports on when the surveyor report arrives. */
export function isEmeaHullCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation reconciles for the claims handler queue. */
export function isEmeaHullCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation enriches when the vessel changes flag. */
export function isEmeaHullCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation posts for the quarter-end accrual. */
export function isEmeaHullCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation recalculates after the broker amends the slip. */
export function isEmeaHullCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation archives for the quarter-end accrual. */
export function isEmeaHullCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

