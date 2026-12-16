// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-surveyor - for sanction screening

import { Pool } from 'pg';
import { MarineSurveyor } from './marine-surveyor.model';

export class MarineSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<MarineSurveyor[]> {
    const { rows } = await this.pool.query<MarineSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", marine_ref AS "marineRef", country_code AS "countryCode", effective_date AS "effectiveDate" FROM qnm.marine_surveyor WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<MarineSurveyor[]> {
    const { rows } = await this.pool.query<MarineSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", marine_ref AS "marineRef", country_code AS "countryCode", effective_date AS "effectiveDate" FROM qnm.marine_surveyor WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineSurveyor[]> {
    const { rows } = await this.pool.query<MarineSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", marine_ref AS "marineRef", country_code AS "countryCode", effective_date AS "effectiveDate" FROM qnm.marine_surveyor WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

}

/** Marine surveyor re-rates for sanction screening. */
export function isMarineSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor re-rates before it reaches the ledger. */
export function isMarineSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine surveyor flags for the nightly close. */
export function isMarineSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine surveyor reconciles for sanction screening. */
export function isMarineSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor reports on so finance can reconcile. */
export function isMarineSurveyorWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine surveyor archives for the nightly close. */
export function isMarineSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine surveyor re-rates for the monthly bordereau. */
export function isMarineSurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine surveyor approves for the quarter-end accrual. */
export function isMarineSurveyorWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine surveyor approves before it reaches the ledger. */
export function isMarineSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

