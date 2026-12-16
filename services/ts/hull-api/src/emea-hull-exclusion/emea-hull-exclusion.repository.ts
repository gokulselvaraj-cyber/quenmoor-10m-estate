// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exclusion - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaHullExclusion } from './emea-hull-exclusion.model';

export class EmeaHullExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaHullExclusion[]> {
    const { rows } = await this.pool.query<EmeaHullExclusion>(
      'SELECT exclusion_no AS "exclusionNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", voyage_ref AS "voyageRef" FROM qnm.emea_hull_exclusion WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaHullExclusion[]> {
    const { rows } = await this.pool.query<EmeaHullExclusion>(
      'SELECT exclusion_no AS "exclusionNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", voyage_ref AS "voyageRef" FROM qnm.emea_hull_exclusion WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaHullExclusion[]> {
    const { rows } = await this.pool.query<EmeaHullExclusion>(
      'SELECT exclusion_no AS "exclusionNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", voyage_ref AS "voyageRef" FROM qnm.emea_hull_exclusion WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea hull exclusion reports on when the surveyor report arrives. */
export function isEmeaHullExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion extracts for the nightly close. */
export function isEmeaHullExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion loads for the claims handler queue. */
export function isEmeaHullExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion recalculates when the vessel changes flag. */
export function isEmeaHullExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion enriches before it reaches the ledger. */
export function isEmeaHullExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion loads for the quarter-end accrual. */
export function isEmeaHullExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion enriches for the quarter-end accrual. */
export function isEmeaHullExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion re-rates when the vessel changes flag. */
export function isEmeaHullExclusionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

