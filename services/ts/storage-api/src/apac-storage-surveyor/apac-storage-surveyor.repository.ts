// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-surveyor - for the monthly bordereau

import { Pool } from 'pg';
import { ApacStorageSurveyor } from './apac-storage-surveyor.model';

export class ApacStorageSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacStorageSurveyor[]> {
    const { rows } = await this.pool.query<ApacStorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.apac_storage_surveyor WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findBySurveyorNo(surveyorNo: string): Promise<ApacStorageSurveyor[]> {
    const { rows } = await this.pool.query<ApacStorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.apac_storage_surveyor WHERE surveyor_no = $1 ORDER BY storage_ref LIMIT 100',
      [surveyorNo],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<ApacStorageSurveyor[]> {
    const { rows } = await this.pool.query<ApacStorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", created_ts AS "createdTs" FROM qnm.apac_storage_surveyor WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac storage surveyor reconciles for the nightly close. */
export function isApacStorageSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor validates for the quarter-end accrual. */
export function isApacStorageSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor reconciles when the surveyor report arrives. */
export function isApacStorageSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor enriches when the vessel changes flag. */
export function isApacStorageSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor recalculates after the broker amends the slip. */
export function isApacStorageSurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor validates for the monthly bordereau. */
export function isApacStorageSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor allocates for the claims handler queue. */
export function isApacStorageSurveyorWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage surveyor extracts so finance can reconcile. */
export function isApacStorageSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

