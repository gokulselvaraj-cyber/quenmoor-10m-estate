// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-voyage - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaHullVoyage } from './emea-hull-voyage.model';

export class EmeaHullVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaHullVoyage[]> {
    const { rows } = await this.pool.query<EmeaHullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", container_count AS "containerCount" FROM qnm.emea_hull_voyage WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<EmeaHullVoyage[]> {
    const { rows } = await this.pool.query<EmeaHullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", container_count AS "containerCount" FROM qnm.emea_hull_voyage WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaHullVoyage[]> {
    const { rows } = await this.pool.query<EmeaHullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", container_count AS "containerCount" FROM qnm.emea_hull_voyage WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea hull voyage posts for sanction screening. */
export function isEmeaHullVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage loads once the treaty year rolls over. */
export function isEmeaHullVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reconciles for the nightly close. */
export function isEmeaHullVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage flags when the surveyor report arrives. */
export function isEmeaHullVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reports on for the claims handler queue. */
export function isEmeaHullVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull voyage posts after the broker amends the slip. */
export function isEmeaHullVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage extracts for sanction screening. */
export function isEmeaHullVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reconciles when the vessel changes flag. */
export function isEmeaHullVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage allocates for the nightly close. */
export function isEmeaHullVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

