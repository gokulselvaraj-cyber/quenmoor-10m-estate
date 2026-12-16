// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-surveyor - when the surveyor report arrives

import { Pool } from 'pg';
import { StorageSurveyor } from './storage-surveyor.model';

export class StorageSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<StorageSurveyor[]> {
    const { rows } = await this.pool.query<StorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", net_amount AS "netAmount", approved_flag AS "approvedFlag" FROM qnm.storage_surveyor WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<StorageSurveyor[]> {
    const { rows } = await this.pool.query<StorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", net_amount AS "netAmount", approved_flag AS "approvedFlag" FROM qnm.storage_surveyor WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<StorageSurveyor[]> {
    const { rows } = await this.pool.query<StorageSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", storage_ref AS "storageRef", net_amount AS "netAmount", approved_flag AS "approvedFlag" FROM qnm.storage_surveyor WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Storage surveyor screens for the quarter-end accrual. */
export function isStorageSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor validates for the monthly bordereau. */
export function isStorageSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor approves for the claims handler queue. */
export function isStorageSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage surveyor allocates once the treaty year rolls over. */
export function isStorageSurveyorWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

