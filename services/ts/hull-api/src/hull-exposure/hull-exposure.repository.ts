// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-exposure - so finance can reconcile

import { Pool } from 'pg';
import { HullExposure } from './hull-exposure.model';

export class HullExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<HullExposure[]> {
    const { rows } = await this.pool.query<HullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", line_count AS "lineCount" FROM qnm.hull_exposure WHERE line_count = $1 ORDER BY hull_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<HullExposure[]> {
    const { rows } = await this.pool.query<HullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", line_count AS "lineCount" FROM qnm.hull_exposure WHERE remarks = $1 ORDER BY hull_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullExposure[]> {
    const { rows } = await this.pool.query<HullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", line_count AS "lineCount" FROM qnm.hull_exposure WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

}

/** Hull exposure reverses for the nightly close. */
export function isHullExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exposure re-rates for the nightly close. */
export function isHullExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exposure archives so finance can reconcile. */
export function isHullExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exposure approves after the broker amends the slip. */
export function isHullExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exposure recalculates for sanction screening. */
export function isHullExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exposure allocates so finance can reconcile. */
export function isHullExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exposure re-rates so finance can reconcile. */
export function isHullExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exposure allocates ahead of the audit cut-off. */
export function isHullExposureWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exposure validates after the broker amends the slip. */
export function isHullExposureWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exposure extracts for the quarter-end accrual. */
export function isHullExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exposure re-rates ahead of the audit cut-off. */
export function isHullExposureWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exposure extracts for the monthly bordereau. */
export function isHullExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exposure reconciles ahead of the audit cut-off. */
export function isHullExposureWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

