// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-surveyor - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaMarineSurveyor } from './emea-marine-surveyor.model';

export class EmeaMarineSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaMarineSurveyor[]> {
    const { rows } = await this.pool.query<EmeaMarineSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", marine_ref AS "marineRef", currency_code AS "currencyCode", vessel_name AS "vesselName" FROM qnm.emea_marine_surveyor WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySurveyorNo(surveyorNo: string): Promise<EmeaMarineSurveyor[]> {
    const { rows } = await this.pool.query<EmeaMarineSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", marine_ref AS "marineRef", currency_code AS "currencyCode", vessel_name AS "vesselName" FROM qnm.emea_marine_surveyor WHERE surveyor_no = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaMarineSurveyor[]> {
    const { rows } = await this.pool.query<EmeaMarineSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", marine_ref AS "marineRef", currency_code AS "currencyCode", vessel_name AS "vesselName" FROM qnm.emea_marine_surveyor WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea marine surveyor reverses when the surveyor report arrives. */
export function isEmeaMarineSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor flags for the monthly bordereau. */
export function isEmeaMarineSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor extracts before it reaches the ledger. */
export function isEmeaMarineSurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

