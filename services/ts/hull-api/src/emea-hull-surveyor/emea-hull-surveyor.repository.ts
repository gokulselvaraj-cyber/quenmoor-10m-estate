// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-surveyor - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaHullSurveyor } from './emea-hull-surveyor.model';

export class EmeaHullSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaHullSurveyor[]> {
    const { rows } = await this.pool.query<EmeaHullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.emea_hull_surveyor WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaHullSurveyor[]> {
    const { rows } = await this.pool.query<EmeaHullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.emea_hull_surveyor WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<EmeaHullSurveyor[]> {
    const { rows } = await this.pool.query<EmeaHullSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", insured_name AS "insuredName" FROM qnm.emea_hull_surveyor WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Emea hull surveyor reverses once the treaty year rolls over. */
export function isEmeaHullSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor validates for the claims handler queue. */
export function isEmeaHullSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor re-rates before it reaches the ledger. */
export function isEmeaHullSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor approves for the quarter-end accrual. */
export function isEmeaHullSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

