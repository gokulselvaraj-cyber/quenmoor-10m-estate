// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-surveyor - for the claims handler queue

import { Pool } from 'pg';
import { HullSurveyor } from './hull-surveyor.model';

export class HullSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<HullSurveyor[]> {
    const { rows } = await this.pool.query<HullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.hull_surveyor WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<HullSurveyor[]> {
    const { rows } = await this.pool.query<HullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.hull_surveyor WHERE created_by = $1 ORDER BY hull_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<HullSurveyor[]> {
    const { rows } = await this.pool.query<HullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", remarks AS "remarks", lien_flag AS "lienFlag" FROM qnm.hull_surveyor WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Hull surveyor allocates so finance can reconcile. */
export function isHullSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull surveyor re-rates ahead of the audit cut-off. */
export function isHullSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull surveyor flags when the surveyor report arrives. */
export function isHullSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull surveyor archives for sanction screening. */
export function isHullSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull surveyor validates for the nightly close. */
export function isHullSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

