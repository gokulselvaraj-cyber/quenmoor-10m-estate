// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-exposure - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacHullExposure } from './apac-hull-exposure.model';

export class ApacHullExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacHullExposure[]> {
    const { rows } = await this.pool.query<ApacHullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", country_code AS "countryCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_hull_exposure WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacHullExposure[]> {
    const { rows } = await this.pool.query<ApacHullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", country_code AS "countryCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_hull_exposure WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacHullExposure[]> {
    const { rows } = await this.pool.query<ApacHullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", country_code AS "countryCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_hull_exposure WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Apac hull exposure extracts when the surveyor report arrives. */
export function isApacHullExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure loads so finance can reconcile. */
export function isApacHullExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure reports on for the quarter-end accrual. */
export function isApacHullExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull exposure reverses when the vessel changes flag. */
export function isApacHullExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull exposure reports on after the broker amends the slip. */
export function isApacHullExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull exposure extracts after the broker amends the slip. */
export function isApacHullExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull exposure loads for the nightly close. */
export function isApacHullExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure allocates for the quarter-end accrual. */
export function isApacHullExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure loads for the monthly bordereau. */
export function isApacHullExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure approves for the nightly close. */
export function isApacHullExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

