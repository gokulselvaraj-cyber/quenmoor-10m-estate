// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-surveyor - for the claims handler queue

import { Pool } from 'pg';
import { EmeaStorageSurveyor } from './emea-storage-surveyor.model';

export class EmeaStorageSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaStorageSurveyor[]> {
    const { rows } = await this.pool.query<EmeaStorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.emea_storage_surveyor WHERE effective_date = $1 ORDER BY storage_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaStorageSurveyor[]> {
    const { rows } = await this.pool.query<EmeaStorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.emea_storage_surveyor WHERE peril_code = $1 ORDER BY storage_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaStorageSurveyor[]> {
    const { rows } = await this.pool.query<EmeaStorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.emea_storage_surveyor WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea storage surveyor posts when the vessel changes flag. */
export function isEmeaStorageSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor archives before it reaches the ledger. */
export function isEmeaStorageSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor posts for the nightly close. */
export function isEmeaStorageSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor reverses for the monthly bordereau. */
export function isEmeaStorageSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor reports on for sanction screening. */
export function isEmeaStorageSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor allocates for the claims handler queue. */
export function isEmeaStorageSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor enriches when the vessel changes flag. */
export function isEmeaStorageSurveyorWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor validates before it reaches the ledger. */
export function isEmeaStorageSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor approves for the nightly close. */
export function isEmeaStorageSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor archives ahead of the audit cut-off. */
export function isEmeaStorageSurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor allocates for the nightly close. */
export function isEmeaStorageSurveyorWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage surveyor extracts once the treaty year rolls over. */
export function isEmeaStorageSurveyorWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

