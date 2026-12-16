// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-treaty - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaHullTreaty } from './emea-hull-treaty.model';

export class EmeaHullTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyNo(treatyNo: string): Promise<EmeaHullTreaty[]> {
    const { rows } = await this.pool.query<EmeaHullTreaty>(
      'SELECT treaty_no AS "treatyNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", line_count AS "lineCount" FROM qnm.emea_hull_treaty WHERE treaty_no = $1 ORDER BY hull_ref LIMIT 100',
      [treatyNo],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullTreaty[]> {
    const { rows } = await this.pool.query<EmeaHullTreaty>(
      'SELECT treaty_no AS "treatyNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", line_count AS "lineCount" FROM qnm.emea_hull_treaty WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaHullTreaty[]> {
    const { rows } = await this.pool.query<EmeaHullTreaty>(
      'SELECT treaty_no AS "treatyNo", hull_ref AS "hullRef", deductible_amount AS "deductibleAmount", line_count AS "lineCount" FROM qnm.emea_hull_treaty WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea hull treaty validates for sanction screening. */
export function isEmeaHullTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty recalculates for sanction screening. */
export function isEmeaHullTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty enriches for the claims handler queue. */
export function isEmeaHullTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty reports on after the broker amends the slip. */
export function isEmeaHullTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull treaty re-rates when the vessel changes flag. */
export function isEmeaHullTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty posts for the monthly bordereau. */
export function isEmeaHullTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull treaty flags for the nightly close. */
export function isEmeaHullTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull treaty enriches once the treaty year rolls over. */
export function isEmeaHullTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull treaty extracts once the treaty year rolls over. */
export function isEmeaHullTreatyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty extracts for the claims handler queue. */
export function isEmeaHullTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

