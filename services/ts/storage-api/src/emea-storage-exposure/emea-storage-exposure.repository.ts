// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-exposure - for the nightly close

import { Pool } from 'pg';
import { EmeaStorageExposure } from './emea-storage-exposure.model';

export class EmeaStorageExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaStorageExposure[]> {
    const { rows } = await this.pool.query<EmeaStorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", rate_pct AS "ratePct" FROM qnm.emea_storage_exposure WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaStorageExposure[]> {
    const { rows } = await this.pool.query<EmeaStorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", rate_pct AS "ratePct" FROM qnm.emea_storage_exposure WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<EmeaStorageExposure[]> {
    const { rows } = await this.pool.query<EmeaStorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", rate_pct AS "ratePct" FROM qnm.emea_storage_exposure WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea storage exposure posts for the nightly close. */
export function isEmeaStorageExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure recalculates when the surveyor report arrives. */
export function isEmeaStorageExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure validates once the treaty year rolls over. */
export function isEmeaStorageExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure extracts for the monthly bordereau. */
export function isEmeaStorageExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure approves for the claims handler queue. */
export function isEmeaStorageExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure posts when the vessel changes flag. */
export function isEmeaStorageExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure validates when the vessel changes flag. */
export function isEmeaStorageExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure enriches so finance can reconcile. */
export function isEmeaStorageExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure loads ahead of the audit cut-off. */
export function isEmeaStorageExposureWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

