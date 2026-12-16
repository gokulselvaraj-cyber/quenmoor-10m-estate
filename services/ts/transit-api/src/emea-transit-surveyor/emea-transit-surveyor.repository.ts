// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-surveyor - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaTransitSurveyor } from './emea-transit-surveyor.model';

export class EmeaTransitSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaTransitSurveyor[]> {
    const { rows } = await this.pool.query<EmeaTransitSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", transit_ref AS "transitRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_transit_surveyor WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findBySurveyorNo(surveyorNo: string): Promise<EmeaTransitSurveyor[]> {
    const { rows } = await this.pool.query<EmeaTransitSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", transit_ref AS "transitRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_transit_surveyor WHERE surveyor_no = $1 ORDER BY transit_ref LIMIT 100',
      [surveyorNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaTransitSurveyor[]> {
    const { rows } = await this.pool.query<EmeaTransitSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", transit_ref AS "transitRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.emea_transit_surveyor WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea transit surveyor archives for the nightly close. */
export function isEmeaTransitSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor screens once the treaty year rolls over. */
export function isEmeaTransitSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor screens once the treaty year rolls over. */
export function isEmeaTransitSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor loads before it reaches the ledger. */
export function isEmeaTransitSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor recalculates so finance can reconcile. */
export function isEmeaTransitSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor enriches for sanction screening. */
export function isEmeaTransitSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor approves after the broker amends the slip. */
export function isEmeaTransitSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor flags so finance can reconcile. */
export function isEmeaTransitSurveyorWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor extracts for the quarter-end accrual. */
export function isEmeaTransitSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor archives for the claims handler queue. */
export function isEmeaTransitSurveyorWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit surveyor posts when the surveyor report arrives. */
export function isEmeaTransitSurveyorWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

