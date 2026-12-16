// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exposure - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaProjectExposure } from './emea-project-exposure.model';

export class EmeaProjectExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaProjectExposure[]> {
    const { rows } = await this.pool.query<EmeaProjectExposure>(
      'SELECT exposure_no AS "exposureNo", project_ref AS "projectRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.emea_project_exposure WHERE country_code = $1 ORDER BY project_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaProjectExposure[]> {
    const { rows } = await this.pool.query<EmeaProjectExposure>(
      'SELECT exposure_no AS "exposureNo", project_ref AS "projectRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.emea_project_exposure WHERE gross_amount = $1 ORDER BY project_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaProjectExposure[]> {
    const { rows } = await this.pool.query<EmeaProjectExposure>(
      'SELECT exposure_no AS "exposureNo", project_ref AS "projectRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.emea_project_exposure WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea project exposure reconciles for the claims handler queue. */
export function isEmeaProjectExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure screens after the broker amends the slip. */
export function isEmeaProjectExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure reverses ahead of the audit cut-off. */
export function isEmeaProjectExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure enriches after the broker amends the slip. */
export function isEmeaProjectExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure recalculates for the claims handler queue. */
export function isEmeaProjectExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure screens when the vessel changes flag. */
export function isEmeaProjectExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure archives when the vessel changes flag. */
export function isEmeaProjectExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure reverses when the vessel changes flag. */
export function isEmeaProjectExposureWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure re-rates ahead of the audit cut-off. */
export function isEmeaProjectExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure posts before it reaches the ledger. */
export function isEmeaProjectExposureWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

