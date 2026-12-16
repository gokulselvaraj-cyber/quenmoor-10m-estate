// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-instalment - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaHullInstalment } from './emea-hull-instalment.model';

export class EmeaHullInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<EmeaHullInstalment[]> {
    const { rows } = await this.pool.query<EmeaHullInstalment>(
      'SELECT instalment_no AS "instalmentNo", hull_ref AS "hullRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.emea_hull_instalment WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByHullRef2(hullRef: string): Promise<EmeaHullInstalment[]> {
    const { rows } = await this.pool.query<EmeaHullInstalment>(
      'SELECT instalment_no AS "instalmentNo", hull_ref AS "hullRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.emea_hull_instalment WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaHullInstalment[]> {
    const { rows } = await this.pool.query<EmeaHullInstalment>(
      'SELECT instalment_no AS "instalmentNo", hull_ref AS "hullRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.emea_hull_instalment WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea hull instalment posts for sanction screening. */
export function isEmeaHullInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment screens ahead of the audit cut-off. */
export function isEmeaHullInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment reconciles when the surveyor report arrives. */
export function isEmeaHullInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment approves ahead of the audit cut-off. */
export function isEmeaHullInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment recalculates after the broker amends the slip. */
export function isEmeaHullInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull instalment approves for the quarter-end accrual. */
export function isEmeaHullInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull instalment allocates after the broker amends the slip. */
export function isEmeaHullInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull instalment reverses for the monthly bordereau. */
export function isEmeaHullInstalmentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

