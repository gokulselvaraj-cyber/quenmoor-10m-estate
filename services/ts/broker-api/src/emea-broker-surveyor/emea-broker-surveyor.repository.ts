// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-surveyor - for sanction screening

import { Pool } from 'pg';
import { EmeaBrokerSurveyor } from './emea-broker-surveyor.model';

export class EmeaBrokerSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaBrokerSurveyor[]> {
    const { rows } = await this.pool.query<EmeaBrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", net_amount AS "netAmount", updated_ts AS "updatedTs" FROM qnm.emea_broker_surveyor WHERE country_code = $1 ORDER BY broker_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaBrokerSurveyor[]> {
    const { rows } = await this.pool.query<EmeaBrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", net_amount AS "netAmount", updated_ts AS "updatedTs" FROM qnm.emea_broker_surveyor WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaBrokerSurveyor[]> {
    const { rows } = await this.pool.query<EmeaBrokerSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", broker_ref AS "brokerRef", net_amount AS "netAmount", updated_ts AS "updatedTs" FROM qnm.emea_broker_surveyor WHERE net_amount = $1 ORDER BY broker_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea broker surveyor flags for the monthly bordereau. */
export function isEmeaBrokerSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor flags for sanction screening. */
export function isEmeaBrokerSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor posts for sanction screening. */
export function isEmeaBrokerSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor approves so finance can reconcile. */
export function isEmeaBrokerSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor reconciles for the claims handler queue. */
export function isEmeaBrokerSurveyorWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor loads when the surveyor report arrives. */
export function isEmeaBrokerSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor posts for the nightly close. */
export function isEmeaBrokerSurveyorWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor flags when the surveyor report arrives. */
export function isEmeaBrokerSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker surveyor posts when the surveyor report arrives. */
export function isEmeaBrokerSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

