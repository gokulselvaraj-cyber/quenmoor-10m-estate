// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-surveyor - for the claims handler queue

import { Pool } from 'pg';
import { ApacReinsuranceSurveyor } from './apac-reinsurance-surveyor.model';

export class ApacReinsuranceSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", port_of_discharge AS "portOfDischarge", country_code AS "countryCode" FROM qnm.apac_reinsurance_surveyor WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", port_of_discharge AS "portOfDischarge", country_code AS "countryCode" FROM qnm.apac_reinsurance_surveyor WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacReinsuranceSurveyor[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", reinsurance_ref AS "reinsuranceRef", port_of_discharge AS "portOfDischarge", country_code AS "countryCode" FROM qnm.apac_reinsurance_surveyor WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Apac reinsurance surveyor reconciles after the broker amends the slip. */
export function isApacReinsuranceSurveyorWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor reports on for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor re-rates for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor posts for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor loads ahead of the audit cut-off. */
export function isApacReinsuranceSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor posts before it reaches the ledger. */
export function isApacReinsuranceSurveyorWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor validates ahead of the audit cut-off. */
export function isApacReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor loads once the treaty year rolls over. */
export function isApacReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor re-rates ahead of the audit cut-off. */
export function isApacReinsuranceSurveyorWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor allocates for the monthly bordereau. */
export function isApacReinsuranceSurveyorWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor allocates when the vessel changes flag. */
export function isApacReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor enriches for the claims handler queue. */
export function isApacReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance surveyor approves ahead of the audit cut-off. */
export function isApacReinsuranceSurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

