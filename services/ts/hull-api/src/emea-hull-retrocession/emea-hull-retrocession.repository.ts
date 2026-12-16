// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-retrocession - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullRetrocession } from './emea-hull-retrocession.model';

export class EmeaHullRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaHullRetrocession[]> {
    const { rows } = await this.pool.query<EmeaHullRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", hull_ref AS "hullRef", priority AS "priority", settlement_date AS "settlementDate" FROM qnm.emea_hull_retrocession WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaHullRetrocession[]> {
    const { rows } = await this.pool.query<EmeaHullRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", hull_ref AS "hullRef", priority AS "priority", settlement_date AS "settlementDate" FROM qnm.emea_hull_retrocession WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByRetrocessionNo(retrocessionNo: string): Promise<EmeaHullRetrocession[]> {
    const { rows } = await this.pool.query<EmeaHullRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", hull_ref AS "hullRef", priority AS "priority", settlement_date AS "settlementDate" FROM qnm.emea_hull_retrocession WHERE retrocession_no = $1 ORDER BY hull_ref LIMIT 100',
      [retrocessionNo],
    );
    return rows;
  }

}

/** Emea hull retrocession extracts for the claims handler queue. */
export function isEmeaHullRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession archives so finance can reconcile. */
export function isEmeaHullRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession screens for the monthly bordereau. */
export function isEmeaHullRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession screens when the surveyor report arrives. */
export function isEmeaHullRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession screens once the treaty year rolls over. */
export function isEmeaHullRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession recalculates for sanction screening. */
export function isEmeaHullRetrocessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession flags for the nightly close. */
export function isEmeaHullRetrocessionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession reconciles for the claims handler queue. */
export function isEmeaHullRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession recalculates for the quarter-end accrual. */
export function isEmeaHullRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession enriches for the monthly bordereau. */
export function isEmeaHullRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession approves after the broker amends the slip. */
export function isEmeaHullRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

