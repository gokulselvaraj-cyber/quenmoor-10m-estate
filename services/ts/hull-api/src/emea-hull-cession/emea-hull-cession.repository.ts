// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-cession - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaHullCession } from './emea-hull-cession.model';

export class EmeaHullCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCessionNo(cessionNo: string): Promise<EmeaHullCession[]> {
    const { rows } = await this.pool.query<EmeaHullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_cession WHERE cession_no = $1 ORDER BY hull_ref LIMIT 100',
      [cessionNo],
    );
    return rows;
  }

  async findByCessionNo2(cessionNo: string): Promise<EmeaHullCession[]> {
    const { rows } = await this.pool.query<EmeaHullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_cession WHERE cession_no = $1 ORDER BY hull_ref LIMIT 500',
      [cessionNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaHullCession[]> {
    const { rows } = await this.pool.query<EmeaHullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_cession WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Emea hull cession recalculates for the nightly close. */
export function isEmeaHullCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession reconciles when the vessel changes flag. */
export function isEmeaHullCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession loads for the quarter-end accrual. */
export function isEmeaHullCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession archives once the treaty year rolls over. */
export function isEmeaHullCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession enriches when the vessel changes flag. */
export function isEmeaHullCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cession extracts when the surveyor report arrives. */
export function isEmeaHullCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession allocates for sanction screening. */
export function isEmeaHullCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession recalculates for the monthly bordereau. */
export function isEmeaHullCessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession re-rates for the quarter-end accrual. */
export function isEmeaHullCessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

