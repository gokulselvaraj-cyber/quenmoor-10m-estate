// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-limit - for sanction screening

import { Pool } from 'pg';
import { EmeaHullLimit } from './emea-hull-limit.model';

export class EmeaHullLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<EmeaHullLimit[]> {
    const { rows } = await this.pool.query<EmeaHullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_hull_limit WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaHullLimit[]> {
    const { rows } = await this.pool.query<EmeaHullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_hull_limit WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaHullLimit[]> {
    const { rows } = await this.pool.query<EmeaHullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_hull_limit WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea hull limit flags when the surveyor report arrives. */
export function isEmeaHullLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull limit reconciles for sanction screening. */
export function isEmeaHullLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull limit approves for sanction screening. */
export function isEmeaHullLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit validates when the vessel changes flag. */
export function isEmeaHullLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit reconciles for the quarter-end accrual. */
export function isEmeaHullLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull limit approves for the claims handler queue. */
export function isEmeaHullLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit reports on for the quarter-end accrual. */
export function isEmeaHullLimitWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit enriches when the vessel changes flag. */
export function isEmeaHullLimitWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull limit approves when the surveyor report arrives. */
export function isEmeaHullLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit reports on before it reaches the ledger. */
export function isEmeaHullLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull limit reconciles ahead of the audit cut-off. */
export function isEmeaHullLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

