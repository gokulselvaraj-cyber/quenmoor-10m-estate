// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-surveyor - for the claims handler queue

import { Pool } from 'pg';
import { TransitSurveyor } from './transit-surveyor.model';

export class TransitSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<TransitSurveyor[]> {
    const { rows } = await this.pool.query<TransitSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.transit_surveyor WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<TransitSurveyor[]> {
    const { rows } = await this.pool.query<TransitSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.transit_surveyor WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<TransitSurveyor[]> {
    const { rows } = await this.pool.query<TransitSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.transit_surveyor WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Transit surveyor approves for sanction screening. */
export function isTransitSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor reverses before it reaches the ledger. */
export function isTransitSurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor extracts ahead of the audit cut-off. */
export function isTransitSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor archives ahead of the audit cut-off. */
export function isTransitSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor loads once the treaty year rolls over. */
export function isTransitSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

