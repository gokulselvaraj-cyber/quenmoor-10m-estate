// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-exposure - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaTransitExposure } from './emea-transit-exposure.model';

export class EmeaTransitExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaTransitExposure[]> {
    const { rows } = await this.pool.query<EmeaTransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.emea_transit_exposure WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaTransitExposure[]> {
    const { rows } = await this.pool.query<EmeaTransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.emea_transit_exposure WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaTransitExposure[]> {
    const { rows } = await this.pool.query<EmeaTransitExposure>(
      'SELECT exposure_no AS "exposureNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.emea_transit_exposure WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea transit exposure reports on when the surveyor report arrives. */
export function isEmeaTransitExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure allocates ahead of the audit cut-off. */
export function isEmeaTransitExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exposure validates for the nightly close. */
export function isEmeaTransitExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure archives for the quarter-end accrual. */
export function isEmeaTransitExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure extracts when the surveyor report arrives. */
export function isEmeaTransitExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exposure approves when the vessel changes flag. */
export function isEmeaTransitExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure archives ahead of the audit cut-off. */
export function isEmeaTransitExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure reverses for the nightly close. */
export function isEmeaTransitExposureWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exposure validates for the monthly bordereau. */
export function isEmeaTransitExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exposure approves for the monthly bordereau. */
export function isEmeaTransitExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure enriches once the treaty year rolls over. */
export function isEmeaTransitExposureWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exposure loads ahead of the audit cut-off. */
export function isEmeaTransitExposureWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

