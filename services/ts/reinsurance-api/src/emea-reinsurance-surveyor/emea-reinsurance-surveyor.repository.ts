// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-surveyor - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaReinsuranceSurveyor } from './emea-reinsurance-surveyor.model';

export class EmeaReinsuranceSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", approved_flag AS "approvedFlag" FROM qnm.emea_reinsurance_surveyor WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", approved_flag AS "approvedFlag" FROM qnm.emea_reinsurance_surveyor WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<EmeaReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", approved_flag AS "approvedFlag" FROM qnm.emea_reinsurance_surveyor WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Emea reinsurance surveyor approves once the treaty year rolls over. */
export function isEmeaReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor approves once the treaty year rolls over. */
export function isEmeaReinsuranceSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor screens after the broker amends the slip. */
export function isEmeaReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor approves for the nightly close. */
export function isEmeaReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reverses before it reaches the ledger. */
export function isEmeaReinsuranceSurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor archives so finance can reconcile. */
export function isEmeaReinsuranceSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reverses for the claims handler queue. */
export function isEmeaReinsuranceSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceSurveyorWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reverses for the quarter-end accrual. */
export function isEmeaReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor loads for sanction screening. */
export function isEmeaReinsuranceSurveyorWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor screens for sanction screening. */
export function isEmeaReinsuranceSurveyorWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

