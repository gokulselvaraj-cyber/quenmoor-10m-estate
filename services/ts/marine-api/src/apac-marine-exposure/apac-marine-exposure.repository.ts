// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-exposure - for the claims handler queue

import { Pool } from 'pg';
import { ApacMarineExposure } from './apac-marine-exposure.model';

export class ApacMarineExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ApacMarineExposure[]> {
    const { rows } = await this.pool.query<ApacMarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.apac_marine_exposure WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacMarineExposure[]> {
    const { rows } = await this.pool.query<ApacMarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.apac_marine_exposure WHERE insured_name = $1 ORDER BY marine_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<ApacMarineExposure[]> {
    const { rows } = await this.pool.query<ApacMarineExposure>(
      'SELECT exposure_no AS "exposureNo", marine_ref AS "marineRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.apac_marine_exposure WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Apac marine exposure archives once the treaty year rolls over. */
export function isApacMarineExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exposure validates for the nightly close. */
export function isApacMarineExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure re-rates for the quarter-end accrual. */
export function isApacMarineExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure posts for the quarter-end accrual. */
export function isApacMarineExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure screens when the surveyor report arrives. */
export function isApacMarineExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reconciles after the broker amends the slip. */
export function isApacMarineExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exposure validates for sanction screening. */
export function isApacMarineExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exposure extracts so finance can reconcile. */
export function isApacMarineExposureWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reports on when the vessel changes flag. */
export function isApacMarineExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure approves for the monthly bordereau. */
export function isApacMarineExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exposure screens so finance can reconcile. */
export function isApacMarineExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

