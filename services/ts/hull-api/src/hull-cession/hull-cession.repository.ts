// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-cession - once the treaty year rolls over

import { Pool } from 'pg';
import { HullCession } from './hull-cession.model';

export class HullCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<HullCession[]> {
    const { rows } = await this.pool.query<HullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", remarks AS "remarks", peril_code AS "perilCode" FROM qnm.hull_cession WHERE priority = $1 ORDER BY hull_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<HullCession[]> {
    const { rows } = await this.pool.query<HullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", remarks AS "remarks", peril_code AS "perilCode" FROM qnm.hull_cession WHERE peril_code = $1 ORDER BY hull_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullCession[]> {
    const { rows } = await this.pool.query<HullCession>(
      'SELECT cession_no AS "cessionNo", hull_ref AS "hullRef", remarks AS "remarks", peril_code AS "perilCode" FROM qnm.hull_cession WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

}

/** Hull cession re-rates after the broker amends the slip. */
export function isHullCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession screens after the broker amends the slip. */
export function isHullCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull cession screens for sanction screening. */
export function isHullCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cession reconciles for the quarter-end accrual. */
export function isHullCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull cession extracts for the claims handler queue. */
export function isHullCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cession posts so finance can reconcile. */
export function isHullCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull cession reports on when the vessel changes flag. */
export function isHullCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull cession archives for the nightly close. */
export function isHullCessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cession loads when the surveyor report arrives. */
export function isHullCessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull cession approves for the claims handler queue. */
export function isHullCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

